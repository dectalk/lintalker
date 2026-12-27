# lintalker
# lintalker
# lintalker

## Command line

```
wintalker [-v NAME|N] [-r WPM] [-vp DIR] [-o FILE] [-22k] [-l] "text to speak"
```

* `-v` voice, by name or number (`-l` lists them)
* `-r` speaking rate, 20 to 960 words a minute (default: the voice's own, 120 to 160).
  `[[rate N]]` in the text works too.
* `-o` output WAV file (default `output.wav`)
* `-22k` write 22050 Hz with each sample doubled, as the Mac's sound output had it.
  Without it the file is 11025 Hz, the rate the synthesiser makes the voice at.

`English.lex` must be next to the program.

## Speech rate

From 120 to 200 words a minute the engine times the speech itself. Below 120 it
slows the pauses and hardly the words, and above 200 it loses its intonation and
slurs, so outside that band the speech is made at 120 or 200 and its frames are read
slower or faster, SoftVoice's way: formants and pitch move smoothly from frame to
frame, a burst or a hiss starts and stops where it did, and frames passed over at
speed still count. 20 words a minute is 20, and 960 is 960.

