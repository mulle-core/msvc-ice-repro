// Minimal reproducer for MSVC C1001 Internal Compiler Error
// The crash occurs during code generation of a function with
// multiple memcpy calls with small constant sizes.
//
#include <string.h>
#include <stddef.h>
#include <stdlib.h>

struct mulle_allocator;

extern struct mulle_allocator   mulle_default_allocator;

extern void  *mulle_allocator_realloc( struct mulle_allocator *allocator,
                                       void *p,
                                       size_t size);
extern void   mulle_allocator_free( struct mulle_allocator *allocator,
                                    void *p);
extern char  *mulle_allocator_strdup( struct mulle_allocator *allocator,
                                      const char *s);

struct callback
{
   char  *(*describe)( void *info, void *value, struct mulle_allocator **p_allocator);
};

struct enumerator
{
   void  *_storage;
   int    _index;
};

extern struct enumerator  make_enumerator( void *assoc);
extern int                enumerator_next( struct enumerator *rover,
                                           void **key,
                                           void **value);

char   *describe( void *assoc,
                  struct callback *keycb,
                  struct callback *valuecb,
                  struct mulle_allocator *allocator)
{
   char                   *result;
   char                   *key;
   char                   *value;
   int                    separate;
   size_t                 len;
   size_t                 key_len;
   size_t                 value_len;
   struct enumerator      rover;
   void                   *item_key;
   void                   *item_value;
   struct mulle_allocator *key_allocator;
   struct mulle_allocator *value_allocator;

   result = NULL;
   len    = 0;
   rover  = make_enumerator( assoc);
   while( enumerator_next( &rover, &item_key, &item_value))
   {
      key_allocator   = allocator ? allocator : &mulle_default_allocator;
      value_allocator = key_allocator;

      key       = (*keycb->describe)( keycb, item_key, &key_allocator);
      key_len   = strlen( key);

      value     = (*valuecb->describe)( valuecb, item_value, &value_allocator);
      value_len = strlen( value);

      separate  = result != NULL;
      result    = mulle_allocator_realloc( allocator,
                                           result,
                                           len + (separate * 2) + 2 + key_len + 1
                                            + 2 + value_len + 2 + 1);

      if( separate)
      {
         memcpy( &result[ len], ", ", 2);
         len   += 2;
      }

      memcpy( &result[ len], "{ ", 2);
      len   += 2;

      memcpy( &result[ len], key, key_len);
      len += key_len;

      memcpy( &result[ len], ", ", 2);
      len   += 2;

      memcpy( &result[ len], value, value_len);
      len += value_len;

      memcpy( &result[ len], " }", 2);
      len   += 2;

      if( value_allocator)
         mulle_allocator_free( value_allocator, value);

      if( key_allocator)
         mulle_allocator_free( key_allocator, key);
   }

   if( ! result)
      return( mulle_allocator_strdup( allocator, "*empty*"));

   result[ len] = 0;
   return( result);
}
