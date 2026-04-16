# Unified Ease Erase (UEE) 🔒
### Team Athena | ECLearnix Hackathon 360° - 3.0 | KPRIET

> Automate IT data wiping with a single config file system.

---

## 📌 Problem Statement
Manual data wiping is slow, error-prone, and inconsistent. Lack of automation increases data breach risks and there is no verifiable proof of erasure for audits.

## 💡 Solution
UEE is a secure, automated data wiping tool with:
- **Basic Mode** — Simple TUI/GUI for general users
- **Advanced Mode** — CLI with config file automation for IT Admins
- **Certificate Generation** — Digitally signed proof of erasure (GnuPG in production)

---

## 🚀 Features
| Feature | Status |
|---|---|
| Basic Mode (TUI) | ✅ |
| Advanced Mode (CLI) | ✅ |
| Single Config File Automation | ✅ |
| Multiple Wipe Methods | ✅ |
| Wipe Certificate Generation | ✅ |
| Android Support | 🔄 Planned |
| GnuPG Digital Signing | 🔄 Planned |

---

## 🛠️ Tech Stack
- **Language:** C
- **UI:** TUI (ncurses-style terminal)
- **Config:** JSON
- **OS Support:** Windows, Linux (prototype)
- **Planned:** Arch Linux Custom ISO, Android (ADB)

---

## 📂 Project Structure
```
UEE/
├── main.c          # Main source code
├── config.json     # Configuration file for Advanced Mode
├── README.md       # This file
└── UEE_CERT_*.txt  # Generated wipe certificates (after running)
```

---

## ⚙️ How to Build & Run

### Windows (using GCC / MinGW)
**Step 1:** Install GCC from https://winlibs.com (download WinLibs ZIP, extract to C:\gcc)

**Step 2:** Add to PATH: `C:\gcc\bin`

**Step 3:** Open Command Prompt in the UEE folder and run:
```bash
gcc main.c -o uee.exe
uee.exe
```

### Linux
```bash
gcc main.c -o uee
./uee
```

---

## 📋 Config File Format (Advanced Mode)
```json
{
    "device"     : "SampleDrive_01",
    "method"     : "DoD 5220.22M",
    "passes"     : 3,
    "verify"     : 1,
    "output_dir" : "."
}
```

### Supported Wipe Methods
| Method | Passes | Standard |
|---|---|---|
| Fill with Zeros | 1 | Basic |
| Fill with Ones | 1 | Basic |
| DoD 5220.22M | 3 | US DoD |
| Gutmann | 35 | Maximum |

---

## 🏆 Hackathon
- **Event:** ECLearnix International Level Hackathon 360° - 3.0
- **Domain:** Open Challenge Solutions
- **College:** Bannari Amman Institute of Technology
- **Team Lead:** Moneeshkumar V

---

## 👥 Team Members
| Name | Role |
|---|---|
| Moneeshkumar V | SPOC / Team Lead |
| Vikash S | Team Member |
| Nishanth S | Team Member |
| Vikram M S | Team Member |
| Kaviya S | Team Member |
| Nithershna M | Team Member |

---

## 📜 License
MIT License — Free to use for educational purposes.
