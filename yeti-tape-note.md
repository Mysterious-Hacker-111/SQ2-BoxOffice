# cypher creek — word travels fast

quick live notes. the mp4 is also carrying an elf game: its program header and code sit near the end, while the first 64 bytes are still the mp4 header. `recover_yeti.py` rebuilds that header into a separate game file. i decoded the xor-masked map and searched legal crate pushes on the original walls; the crate labels have to go left to right.

## three commands

```bash
xxd -s 0x963dde -l 56 ctfchallennge.mp4
python3 recover_yeti.py ctfchallennge.mp4
./yeti_recovered && ./solve_yeti.sh ./yeti_recovered
```

the last line opens the recovered game; press `q` to quit, then the solver prints the result. i found no seperate win-check branch or banner in this build, so i read the code from the final goal rows.

## result

the solved x positions are a=36, b=38, c=41, d=42. the goal rows read `BCA` and `BGHCD`.

**code: `BCA-BGHCD`**

my first `ABC-DGHIJ` guess was wrong becuase it came from a wall-bypassed layout. this one keeps the walls and takes alot more pushes.
