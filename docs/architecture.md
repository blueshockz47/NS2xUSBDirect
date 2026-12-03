# Architecture

MTP transport -> bounded parser -> SD-only backend -> status UI. Use lazy enumeration, 64-bit sizes, bounded asynchronous buffers and staged uploads. Reject traversal and protected paths; never expose NAND. Test disconnect, full disk, malformed requests and 1/10/25/50 GB transfers. Measure sustained read/write separately.
