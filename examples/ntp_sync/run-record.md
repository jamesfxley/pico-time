# NR-4: does a second `synchronize_ntp()` take the early return?

This is an observation and not a requirement. The specification states
NR-4 and names this device run as its evidence; the run and its conditions
live here (`EN-06.7`). A result is a property of the configuration below.

Re-run by building and flashing `pico_time_ntp_sync` as `README.md` says,
with the console attached before the board boots.

A run records these conditions: date, the pico-time, emb-util and
pico-logging revisions, the board, the Pico SDK, lwIP and toolchain
versions, the build type, the stdio route, the lwIP options target and the
NTP server.
The network's name and credentials are not recorded.

## The 0.3.0 run

| Condition | Value |
|---|---|
| Date | 2026-12-10 |
| pico-time | `de2b624` (0.3.0) |
| emb-util | `196bd98` (0.2.0) |
| pico-logging | `19cd71d` (0.2.0) |
| Board | Pico 2 W (RP2350), `clk_sys` 150 MHz (SDK default) |
| Pico SDK | 2.3.0, lwIP 2.2.1 |
| Toolchain | arm-none-eabi-gcc 14.2.1 20241119 |
| Build type | `Release` |
| stdio | USB only (`pico_enable_stdio_usb` 1, UART 0) |
| lwIP options | `pico_time_lwipopts_fallback` |
| NTP server | `pool.ntp.org` |

Console, from the Wi-Fi join. The version banner and the lines before
the join printed before the console attached, so the image's revision
rests on the build above. Colour codes are stripped and the network name
is replaced by `<ssid>`:

```text
1970-01-01 00:00:02.744 [INFO] main.cpp:66: Joining <ssid>
1970-01-01 00:00:17.994 [INFO] main.cpp:77: Wi-Fi up
2026-12-10 09:41:57.790 [INFO] ntp_client.cpp:37: NTP: Synchronized to 2026-12-10 09:41:57 UTC
2026-12-10 09:41:57.791 [INFO] main.cpp:41: post-sync: epoch=1796895717 (2026-12-10 09:41:57 UTC)
2026-12-10 09:41:57.791 [INFO] main.cpp:118: Re-synchronizing (expect an immediate ok, no traffic)
2026-12-10 09:41:57.792 [INFO] main.cpp:120: second synchronize_ntp() ok=true
2026-12-10 09:42:00.792 [INFO] main.cpp:41: after 3s: epoch=1796895720 (2026-12-10 09:42:00 UTC)
2026-12-10 09:42:00.793 [INFO] main.cpp:126: Example complete
2026-12-10 09:42:00.793 [INFO] main.cpp:47: Parked (example complete); USB stays live for reflash
```

The second call returned ok 1 ms after the re-synchronising line, in log
time, and printed no `NTP: Synchronized` line. `synchronize_ntp()` prints
that line after every synchronisation it completes
(`src/time_sync/ntp_client.cpp`), and the first call printed it, so the
second call took the early return for an already synchronised clock. That
this return precedes any DNS query or NTP send is established by review of
`ntp_client.cpp`, not by this run: the library logs neither. The log
timestamps include logging, so the run does not measure the call's
duration, and no packet capture was taken (FW-2). The clock advanced by
3 s across the 3 s observation delay.
