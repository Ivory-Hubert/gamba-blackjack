# Gamba Blackjack
Text-based terminal blackjack with a realistic 52 card deck and rules. The deck gets shuffled after every round and on top of the standard moves the player can surrender too, losing half their bet.

* Requirements: C compiler (*also recommended GNU Make*)
* Confirmed to work on Windows and Linux.

## Appearance

Here's a game in progress.

![UI image](docs/ui.png)

## Installation

* Clone the repo.
* I have the [Makefile](./Makefile) in repo root, configured for GCC.
* Run `make` in repo root, currently the output executable's path is `~/.local/bin/gamba`, change if needed. 

**If your terminal does not support 256 colors and/or special characters:**
* Run `make plain` instead of `make`, that option uses 8-16 colors and strips suit symbols.

---
Feedback, suggestions and complaints are always welcome.
Licensed under the terms of the GNU [General Public License version 3](https://www.gnu.org/licenses/gpl-3.0.html)
