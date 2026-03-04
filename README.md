Notes for encoding/decoding Strobecom II signals

Strobecom uses xenon flashes so the pulses themselves are very short. The specification requires a rise time as quick as 10 microseconds.

### Pulse delay lengths

These were discovered by feeding an OSP directly with a signal. The detectors provide some amount of filtering. (times in microseconds)

The times discovered using an Arduino Nano. The exact times might be different due to processor speed/arduino overheads.

```
l 71215  +/- 10 (safe) (Encodes a 0)
s 71090  +/- 10 (safe) (Encodes a 1)
p 71260 +/- 10 (safe)  (Used a separator)
```

### Pattern
Example for encoding 0xEF27. Pattern must be repeated at least twice to decode - ideally just repeats
```
p,    s,s,s,l,s,s,s,s, l,l,s,l,l,s,s,s  
```

Example transmit code in `strobecomii.ino`