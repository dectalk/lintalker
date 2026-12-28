/*
 * Web.c – Emscripten platform entry point for WinTalker.
 *
 * Defines the engine globals (normally in Wavinout.c / src/main.c,
 * both excluded here) and exposes a minimal EMSCRIPTEN_KEEPALIVE API
 * that the JavaScript frontend calls directly.
 *
 * Synthesis is synchronous: wt_speak() blocks until all samples are
 * accumulated in gInstanceStorage->outputBuf, then returns.  The JS
 * side reads the buffer and plays it via the Web Audio API.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <emscripten.h>

#include "linux_compat.h"
#include "SpeechEqu.h"
#include "MT4.h"
#include "Fsynth.h"
#include "Versions.h"
#include "Macintosh.h"

/* ------------------------------------------------------------------ */
/* Engine globals – defined here (Wavinout.c / src/main.c excluded)   */
/* ------------------------------------------------------------------ */

shellVarPtr  gInstanceStorage = NULL;
uintptr_t    gComponentRefcon = 0;
short        gDoDT            = 0;
short        gSpeechIsDone    = 0;
char         msg[MSG_LEN+1]   = {0};

/* ------------------------------------------------------------------ */
/* Platform layer (Linux.c)                                            */
/* ------------------------------------------------------------------ */

extern long _OpenSpeech  (void);
extern long _CloseSpeech (shellVarPtr svv);
extern long _SpeakBuffer (shellVarPtr svv, Ptr textBuf, long byteLen, long controlFlags);
extern long _UseVoice    (shellVarPtr svv, short index);

/* ------------------------------------------------------------------ */
/* Exported API                                                        */
/* ------------------------------------------------------------------ */

/* Initialise the speech engine.  Call once on page load.
 * Returns 0 on success, non-zero on error. */
EMSCRIPTEN_KEEPALIVE
int wt_init (void)
{
    return (int) _OpenSpeech ();
}

/* Select a built-in voice (0 = Fred … 16 = Cellos).
 * Returns 0 on success. */
EMSCRIPTEN_KEEPALIVE
int wt_set_voice (int index)
{
    if (!gInstanceStorage) return -1;
    return (int) _UseVoice (gInstanceStorage, (short) index);
}

/* Synthesise text.  Blocks until complete; audio is in the PCM buffer.
 * Returns 0 on success. */
EMSCRIPTEN_KEEPALIVE
int wt_speak (const char *text)
{
    if (!gInstanceStorage || !text) return -1;
    long r = _SpeakBuffer (gInstanceStorage, (Ptr) text, (long) strlen (text), 0);
    /* The voice is made at 11025 Hz and Say.c writes each sample twice (the point halfway
       from the one before, then itself): keep the samples as made, at 11025 Hz. */
    if (gInstanceStorage->outputBuf && gInstanceStorage->outputLen > 0)
    {
        long i, n = gInstanceStorage->outputLen / 2;
        short *b = gInstanceStorage->outputBuf;
        for (i = 0; i < n; i++) b[i] = b[2 * i + 1];
        gInstanceStorage->outputLen = n;
    }
    return (int) r;
}

/* Pointer to the synthesised PCM buffer (signed 16-bit, 11025 Hz mono).
 * Valid until the next wt_speak() call. */
EMSCRIPTEN_KEEPALIVE
short *wt_get_buffer (void)
{
    if (!gInstanceStorage) return NULL;
    return gInstanceStorage->outputBuf;
}

/* Number of samples in the PCM buffer. */
EMSCRIPTEN_KEEPALIVE
int wt_get_buffer_len (void)
{
    if (!gInstanceStorage) return 0;
    return (int) gInstanceStorage->outputLen;
}

/* Sample rate of the PCM buffer.  Builds before this one returned the doubled 22050 Hz
 * stream and had no wt_sample_rate, so the page plays those at 22050. */
EMSCRIPTEN_KEEPALIVE
int wt_sample_rate (void)
{
    return 11025;
}

/* Shut down the engine. */
EMSCRIPTEN_KEEPALIVE
void wt_close (void)
{
    if (gInstanceStorage)
        _CloseSpeech (gInstanceStorage);
}
