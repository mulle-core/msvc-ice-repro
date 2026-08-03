// Minimal self-contained reproducer for MSVC C1001 Internal Compiler Error
// No external headers except string.h and stddef.h
//
#include <string.h>
#include <stddef.h>

#ifdef _MSC_VER
__declspec(noreturn) void die(void);
#else
__attribute__((noreturn)) void die(void);
#endif

struct mulle_allocator
{
   void   *(*calloc)( size_t n, size_t size, struct mulle_allocator *allocator);
   void   *(*realloc)( void *block, size_t size, struct mulle_allocator *allocator);
   void   (*free)( void *block, struct mulle_allocator *allocator);
   void   (*fail)( struct mulle_allocator *allocator, void *block, size_t size);
   int    (*abafree)( void *aba, void (*p_free)( void *, void *), void *block, void *owner);
   void   *aba;
};

extern struct mulle_allocator   mulle_allocator_default;

static inline void *
   _mulle_allocator_realloc( struct mulle_allocator *p, void *block, size_t size)
{
   void   *q;

   q = (*p->realloc)( block, size, p);
   if( ! q)
      (*p->fail)( p, block, size);
   return( q);
}

static inline void *mulle_allocator_realloc( struct mulle_allocator *p,
                                             void *block,
                                             size_t size)
{
   return( _mulle_allocator_realloc( p ? p : &mulle_allocator_default, block, size));
}

static inline void   _mulle_allocator_free( struct mulle_allocator *p,
                                            void *block)
{
   if( block != (void *) 0)
      (*p->free)( block, p);
}

static inline void   mulle_allocator_free( struct mulle_allocator *p,
                                           void *block)
{
   _mulle_allocator_free( p ? p : &mulle_allocator_default, block);
}

// Opaque types to prevent the optimizer from simplifying everything away
struct enumerator { void *_opaque[4]; };

extern struct enumerator  make_enumerator( void *assoc);
extern int                enumerator_next( struct enumerator *rover,
                                           void **key, void **value);

typedef char *(*describe_fn)( void *info, void *value, struct mulle_allocator **p_allocator);

struct callback
{
   describe_fn   describe;
};


char   *repro( void *assoc,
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

   result = (void *) 0;
   len    = 0;
   rover  = make_enumerator( assoc);
   while( enumerator_next( &rover, &item_key, &item_value))
   {
      key_allocator   = allocator ? allocator : &mulle_allocator_default;
      value_allocator = key_allocator;

      key       = (*keycb->describe)( keycb, item_key, &key_allocator);
      key_len   = strlen( key);

      value     = (*valuecb->describe)( valuecb, item_value, &value_allocator);
      value_len = strlen( value);

      separate  = result != (void *) 0;
      result    = mulle_allocator_realloc( allocator,
                                           result,
                                           len + (separate * 2) + 2 + key_len + 1
                                            + 2 + value_len + 2 + 1);

      memcpy( &result[ len], "{ ", 2);
      len   += 2;

      if( value_allocator)
         mulle_allocator_free( value_allocator, value);

      if( key_allocator)
         mulle_allocator_free( key_allocator, key);
   }

   if( ! result)
      return( (void *) 0);

   result[ len] = 0;
   return( result);
}
