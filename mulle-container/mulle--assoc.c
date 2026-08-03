//
// Reduced mulle--assoc.c - only _mulle__assoc_describe to reproduce MSVC ICE
//
#include "mulle--assoc.h"

#include "include-private.h"

#include "mulle-container-operation.h"
#include "mulle-container-callback.h"
#include "mulle-container-math.h"

#include <stdio.h>


char   *_mulle__assoc_describe( struct mulle__assoc *assoc,
                                struct mulle_container_keyvaluecallback *callback,
                                mulle_pointerpair_compare_t *compare,
                                void *userinfo,
                                struct mulle_allocator *allocator)
{
   char                            *result;
   char                            *key;
   char                            *value;
   int                             separate;
   size_t                          len;
   size_t                          key_len;
   size_t                          value_len;
   struct mulle__assocenumerator   rover;
   struct mulle_pointerpair        item;
   struct mulle_allocator          *key_allocator;
   struct mulle_allocator          *value_allocator;

   result = NULL;
   len    = 0;
   rover = mulle__assoc_enumerate( assoc, callback, compare, userinfo);
   while( _mulle__assocenumerator_next( &rover, &item.key, &item.value))
   {
      key_allocator   = allocator ? allocator : &mulle_default_allocator;
      value_allocator = key_allocator;

      key       = (*callback->keycallback.describe)( &callback->keycallback,
                                                     item.key,
                                                     &key_allocator);
      key_len   = strlen( key);

      value     = (*callback->valuecallback.describe)( &callback->valuecallback,
                                                       item.value,
                                                       &value_allocator);
      value_len = strlen( value);

      separate  = result != NULL;
      result    = mulle_allocator_realloc( allocator,
                                           result,
                                           len + (separate * 2) + 2 + key_len + 1 \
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
   mulle__assocenumerator_done( &rover);

   if( ! result)
      return( mulle_allocator_strdup( allocator, "*empty*"));

   result[ len] = 0;
   return( result);
}
