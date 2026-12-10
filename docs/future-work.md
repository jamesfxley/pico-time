# Future work

Deferred work follows [EN-03.7](../infra/house/standard/engineering/03-documentation.md).

## FW-1 — Pico W (RP2040) validation

### What is absent

Configuration fails on the Pico W (RP2040), and no functional run exists on
that board (AR-7).

### Why it is not built

pico-time depends on pico-logging, whose lock-free assertions do not hold on
the RP2040's ARMv6-M core (pico-logging:FW-1), so the library cannot build for
that board until that entry is built. Validation then needs a Pico W on the
bench.

### What would have to be true to build it

pico-logging completes RP2040 support. The library bootstrap can then omit
`PLATFORM rp2350`, the NTP suite can run on a Pico W, and the RP2350 requirement
can be revised (pico-logging:FW-1, AR-7).

### Version cost

Not breaking under `EN-06.1`: it admits one more board and removes no accepted
configuration.

### Affected repositories

pico-time; pico-logging:FW-1.

## FW-2 — NR-4 direct duration and packet capture

### What is absent

NR-4 requires a second `synchronize_ntp()` call to succeed immediately without
network traffic. Neither the call's duration nor the absence of packets
has been measured directly: log timestamps around the call include logging, and
no packet capture exists.

### Why it is not built

The no-network behaviour follows from `src/time_sync/ntp_client.cpp`, which returns
before transport initialisation when the clock is synchronised. A direct
measurement needs a device run with a timing probe and a capture of the
board's traffic.

### What would have to be true to build it

A device run times the second call directly and captures DNS and NTP traffic
over the same interval, showing no packets.

### Version cost

Not breaking under `EN-06.1`: it adds evidence and changes no interface.

### Affected repositories

pico-time.

## FW-3 — Built

The 0.3.0 device run for NR-4 is recorded in
`examples/ntp_sync/run-record.md`.

## FW-4 — On-target pre-emption inside a clock store

### What is absent

No test on a target ensures that an interrupt reads the wall clock while a
mainline store is in progress. FR-6's device case `irq-clock-read-survives-mainline-set`
samples interrupt reads in windows around spaced stores and does not establish
pre-emption inside a store. emb-util has no on-target evidence for the
slot-ring primitive the clock publishes through either (emb-util:FW-2).

### Why it is not built

A case that lands an interrupt between the writer's word stores needs a timer
interrupt aligned to the store, or an instrumented build of the primitive. The
device suite has neither.

### What would have to be true to build it

A device case on the RP2350's Cortex-M33 lands interrupt reads inside
`WallClock` stores, by a timer interrupt swept across each store or by an
instrumented build of the primitive that holds a store open, and requires
every such read to return a whole permitted value.

### Version cost

Not breaking under `EN-06.1`: it adds evidence and changes no interface.

### Affected repositories

pico-time; emb-util (emb-util:FW-2).
