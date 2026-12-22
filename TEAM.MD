# Group 12 module assignments

Each member is responsible for one module and its demonstration. Each member has ten points of work, split into five for assembly, two for integration, two for tests and one for the demonstration.

| Member | Share | Primary files | Integration responsibility |
|---|---:|---|---|
| Muhammad Saaib (2501305) | 25% | M1_CORE / DATA, ENTRY, MATH32, NORMAL | Validate dimensions and operands, commit both inputs together, provide signed arithmetic and a baseline result |
| Hassan Riaz (2501290) | 25% | M2_RECUR / STRASSEN | Manage the recursive stack, scratch space, block operations, zero padding and cropping |
| Muhammad Waqas Ameer (2501311) | 25% | M3_PROD / BILINEAR, SCHEME, VERIFY | Evaluate the 93 sparse triples, collect method statistics and compare all active outputs |
| Syed Muhammad Bin Arif (2501374) | 25% | M4_UI / SCREEN, MENU, RESULT and MATOPT.ASM | Integrate the display, navigation, result paging, demos, build and DOS startup |

## Shared contract
All includes share one COM segment. DS and ES point at program memory outside screen presentation. A and B are row-major signed words. C and the reference are signed doublewords. The common caller resets counters and clears C before each multiplication. The overflow flag stays set until reset. The inner dimensions are equal by construction.

## Four-part demonstration
1. **Muhammad Saaib - Core**. Press 5, 1, 1. Explain the first cell, 1 times 5 plus 2 times 7 equals 19. Show the eight products. Return with Enter and try a cancelled draft.
2. **Hassan Riaz - Recursion**. Press 5, 2, 4. Show 64 versus 49 products. Explain how each recursive frame restores the workspace pointer and why the 5x5 case pads to 8.
3. **Muhammad Waqas Ameer - Bilinear method**. Press 5, 3, 4. Show 93 products. Trace one U, V and W triple and explain first-write tracking, signed coefficients and verification.
4. **Syed Muhammad Bin Arif - Interface**. Press Tab to switch inputs on the home screen. Enter a rectangular example using 6. Show the 5x5 restriction, a comparison, and how the video buffer is copied into B800h.

Return to the workspace between demonstrations. Each member should be able to explain the shared register conventions and demonstrate one edge case.
