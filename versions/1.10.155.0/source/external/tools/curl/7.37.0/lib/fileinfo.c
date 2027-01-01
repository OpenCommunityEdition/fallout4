/* Only the paths of the #include lines were changed: they start at the root of the source tree. Licence: COPYING in external/tools/curl/7.37.0. */
/***************************************************************************
 *                                  _   _ ____  _
 *  Project                     ___| | | |  _ \| |
 *                             / __| | | | |_) | |
 *                            | (__| |_| |  _ <| |___
 *                             \___|\___/|_| \_\_____|
 *
 * Copyright (C) 2010-2011, Daniel Stenberg, <daniel@haxx.se>, et al.
 *
 * This software is licensed as described in the file COPYING, which
 * you should have received as part of this distribution. The terms
 * are also available at http://curl.haxx.se/docs/copyright.html.
 *
 * You may opt to use, copy, modify, merge, publish, distribute and/or sell
 * copies of the Software, and permit persons to whom the Software is
 * furnished to do so, under the terms of the COPYING file.
 *
 * This software is distributed on an "AS IS" basis, WITHOUT WARRANTY OF ANY
 * KIND, either express or implied.
 *
 ***************************************************************************/

#include "external/tools/curl/7.37.0/lib/curl_setup.h"

#include "external/tools/curl/7.37.0/lib/strdup.h"
#include "external/tools/curl/7.37.0/lib/fileinfo.h"

#define _MPRINTF_REPLACE /* use our functions only */
#include "external/tools/curl/7.37.0/include/curl/mprintf.h"

#include "external/tools/curl/7.37.0/lib/curl_memory.h"
/* The last #include file should be: */
#include "external/tools/curl/7.37.0/lib/memdebug.h"

struct curl_fileinfo *Curl_fileinfo_alloc(void)
{
  struct curl_fileinfo *tmp = malloc(sizeof(struct curl_fileinfo));
  if(!tmp)
    return NULL;
  memset(tmp, 0, sizeof(struct curl_fileinfo));
  return tmp;
}

void Curl_fileinfo_dtor(void *user, void *element)
{
  struct curl_fileinfo *finfo = element;
  (void) user;
  if(!finfo)
    return;

  Curl_safefree(finfo->b_data);

  free(finfo);
}
