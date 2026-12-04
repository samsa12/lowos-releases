# Outside code in LowOS

LowOS is my own kernel, desktop and apps. It also uses code from other projects, which keep their own licences. This list is for the alpha; the full one will be published with the source.

| Project | Used for | Licence |
|---|---|---|
| doomgeneric (based on id Software's Doom source and Chocolate Doom) | the Doom engine, to run Freedoom | GPL-2.0 (source attached to the release) |
| Freedoom | game data for the Doom engine | BSD-3-Clause |
| uACPI | ACPI (power, battery) | MIT |
| BearSSL | HTTPS | MIT |
| SDL2 | game windows and input | zlib |
| Mesa | modern OpenGL | MIT |
| newlib | the C library | various BSD-style licences |
| stb_truetype | font drawing | public domain / MIT |
| Mozilla's root certificate list | trusting HTTPS sites | MPL-2.0 |

Python, Node.js, Go and MongoDB are used to test the Linux compatibility layer. Each has its own licence.

Corrections are welcome: LowOS2026@proton.me.
