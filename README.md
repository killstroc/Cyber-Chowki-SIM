<p align="center"><img src="images/banner.png" width="760" alt="cyber chowki console banner"></p>


# Cyber Chowki SIM — Port Scanner & Risk Checker

A **C++ console program** that works like a security checkpoint (*chowki*) for a small computer lab. It lists the lab's PCs, scans the open ports of one PC, gives it a risk score, and can close its ports — plus a **retro web GUI** that runs on top of the same C++ program.

> **SIM = simulation.** No real network is scanned. The PCs and their open ports are stored in `pcs.txt`, which the program uses like a small database.

Programming Fundamentals project (CS111 / CS111L) · BS Cyber Security, Air University, Islamabad

<p align="center"><img src="images/poster.jpg" width="440" alt="Cyber Chowki SIM poster"></p>

## Features

| Menu option | Function | What it does |
|---|---|---|
| 1 — List PCs | `listpcs()` | Reads every PC from `pcs.txt` and prints a table |
| 2 — Port Scanner | `scanner()`, `portscore()`, `portrisk()`, `servicename()` | Shows a PC's open ports with their services, adds up a risk score and prints LOW / MEDIUM / HIGH / CRITICAL |
| 3 — Port Closer | `portcloser()` | After a confirmation, closes every port of a PC and writes the change back to `pcs.txt` |
| 4 — Exit | | |

### Risk scoring

Every open port gets 0–4 points, and the total gives the risk level:

| Points | Ports |
|---|---|
| 0 | 443 HTTPS, 25 SMTP |
| 1 | 80, 8080 HTTP |
| 2 | 22 SSH, 135 RPC, 139 NetBIOS |
| 3 | 21 FTP, 3306 MySQL, 5900 VNC |
| 4 | 23 Telnet, 445 SMB, 3389 RDP |

**0–2 LOW · 3–7 MEDIUM · 8–14 HIGH · 15+ CRITICAL**

## The database: `pcs.txt`

One line = one PC (a record). Spaces separate the columns:

```
ID  NAME      IP ADDRESS    COUNT  OPEN PORTS
4   Hamza-PC  192.168.1.31  7      21 23 135 139 445 3389 5900
```

`COUNT` tells the program how many port numbers to read before the next PC starts.

## How to run

**Console only**
1. Open `cyber_chowki.cpp` in Dev-C++ (or any Windows C++ compiler).
2. Press **F11** (Compile & Run). Keep `pcs.txt` in the same folder.

**With the retro GUI (Windows)**
1. Compile `cyber_chowki.cpp` so `cyber_chowki.exe` is in this folder (Dev-C++: **F9**).
2. Double-click **`start.bat`**. Your browser opens at `http://localhost:8080`. Keep the black window open.

<p align="center"><img src="images/gui.jpg" width="760" alt="Retro GUI"></p>


### How the GUI works

```
start.bat → server.ps1 (local web server) → opens index.html in the browser
click in GUI → keys sent to server → server runs cyber_chowki.exe with those keys
             → program's printout comes back → GUI draws cards, risk bars and map
```

- The GUI **never scans or scores by itself** — every number comes from `cyber_chowki.exe`.
- One click = the menu keys you would type, e.g. scanning PC 3 sends `2`, `3`, `4`.
- The server only accepts digits as keys, and only saves `pcs.txt` lines in the correct format.
- Adding / editing users in the GUI edits `pcs.txt` directly (the console menu has no add option).
- To reset after closing ports, copy `pcs_backup.txt` over `pcs.txt`.
- `server.py` is the same server in Python (`python server.py`), as a backup if PowerShell is blocked.

## C++ concepts used

Functions · `if` / `else` · `for`, `while` and `do-while` loops · 1D and 2D arrays · constants · file handling with `fstream` · input checking with `cin.fail()` · coloured console text with `windows.h`

## Project files

```
cyber_chowki.cpp    the C++ program
pcs.txt             the PC database
pcs_backup.txt      original data for resetting
index.html          retro GUI
server.ps1          local server (PowerShell) used by start.bat
server.py           same server in Python
start.bat           starts the GUI
images/             poster and GUI screenshot
```

## Author

**Ahmad Abdullah** · BS Cyber Security (BSCYS-1-B), Air University, Islamabad · [@killstroc](https://github.com/killstroc)
