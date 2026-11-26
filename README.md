# RainFall

42 school binary exploitation wargame. Each level is a setuid binary on the RainFall VM; the goal is to read `/home/flagXX/.pass`.

## Layout

```
level00/ ... level10/
bonus01/ ... bonus05/
```

Each level contains:

- `README` — vulnerability analysis and exploitation steps
- `flag` — captured password
- `resources/` — `source.c` and exploit script

## Environment

- Ubuntu 20.04, glibc 2.31
- ASLR disabled, NX enabled
- Non-PIE binaries (except bonus03)
- Stack canaries on later levels

## Levels

| Level | Technique | Flag |
|-------|-----------|------|
| 00 | Stack buffer overflow | `czugaihitjx0lys47blkh0qwtzz1c9g6` |
| 01 | Mid-function bypass | `3309s5bx9kagi0z0qt0erxvivievlh86` |
| 02 | Off-by-one stack pivot | `qeplvibynup98phqb312dkvhtpdkklac` |
| 03 | ret2libc / ROP | `8c33zqo7hytqnsx9h3nb4juf3rdjbd80` |
| 04 | Format string stack pivot / ret2system | `x0w8xdgapz3tjopq2s11a27yro7krazm` |
| 05 | ret2libc / ROP | `67aaawdq0zcaaf3x57yh6irhvyjv3vs5` |
| 06 | Format string canary leak + ROP | `c1t0kg9pklac7x4c7sn7iqgfppkz4usq` |
| 07 | Logic flaw + canary leak + ROP | `s3cgzrg5q78t6xx73ljvm3m2zfwk02ix` |
| 08 | Format string + stack pivot + ret2execve | `l3w1pdvtlapo1nmo8uttd1m0pen4iiuk` |
| 09 | Format string canary leak + ROP | `kl9th7ox72218n3jlf554eymtlaynogo` |
| 10 | Format string canary leak + ROP | `6lhi9nnjkxeye0p1jh1qniao8e89f4mq` |
| bonus01 | Heap overflow / callback overwrite | `8g8nnrrtsasgf9i7etv0s9a21j5f9riw` |
| bonus02 | Use-after-free / function pointer hijack | `l2asy8pwncmqtbwfsu12w1hfv3yf6c30` |
| bonus03 | Format string + ROP (PIE) | `mrc2jp0jsvklrfhjsh5uuwmk26yzyxgq` |
| bonus04 | Buffer overflow + ROP | `d2wlrk7cuuruus7iwfayjdjaiwagj7dl` |
| bonus05 | Format string + ROP | `nvazef2rudbey6zmn8pe6kqzpjufcigw` |
