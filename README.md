# Skylook AI for Windows
 
**Intelligence 0.2 test build** · [Windows builds](https://github.com/hostrywork05-lang/Skylook-AI/actions/workflows/intelligence.yml) · [Setup and privacy](intelligence/START.txt) · [Source](intelligence/Skylook.cs)

[Download Skylook Intelligence x64](https://github.com/hostrywork05-lang/Skylook-AI/raw/refs/heads/main/downloads/Skylook-Intelligence-x64.zip) · [Windows tests and scan](https://github.com/hostrywork05-lang/Skylook-AI/actions/runs/52933390795)

ZIP SHA-256 `e7d693c5b05f287a81e95e8fc2b42f36e25bf1554556ae2501f262bbec397cb5`

 This separate unsigned client supports Gemini questions, screenshot review and Windows speech. A personal Gemini key is required for cloud features. Offline checks use fixtures. The original preview below does not include these new features.


A lightweight Windows x64 tray assistant for quick commands in English and Hindi.

**[Download the Windows x64 preview](https://github.com/hostrywork05-lang/Skylook-AI/raw/refs/heads/main/downloads/Skylook-Windows-x64.zip)** · [Installation and removal](START.txt) · [Checksum](SHA256SUMS)

This preview is unsigned and has not been tested on a physical Windows PC. Test in an isolated Windows environment before distribution. Do not bypass Windows security warnings.

1. Extract the ZIP. Open Skylook-Setup.exe and confirm the per-user installation.
2. Choose Skylook in Start, then press **Ctrl + Alt + Space**.
3. Type a request or use **Win + H** for Windows dictation. Review the action before continuing.
4. Right-click the tray icon to disable or exit.

Calculator, Notepad, web search, email drafts and local notes work without a model key. Search sends your query to Google. Windows dictation can use online services. Notes and remembered phrases are stored locally in plain text. Avoid confidential content.

**हिंदी में** — Start से Skylook खोलें। Ctrl + Alt + Space दबाएँ और “कैलकुलेटर” लिखें। सही विकल्प देखकर Continue दबाएँ। स्क्रीन कंट्रोल के लिए अलग AI सेटअप चाहिए।

## Build from source
Build with Zig 0.13 from this folder

    zig cc -target x86_64-windows-gnu -Wl,--subsystem,windows sky.c sky.rc -o Skylook-Setup.exe -luser32 -lshell32 -Os -s

See START.txt. Basic actions use only Windows. Remember stores an exact phrase to action mapping. No website, browser dashboard or PWA is used.

## Optional desktop agent
Freefall Python engine from user-supplied MIT source. Windows support is experimental. Configure a compatible vision model and decider as described in FREEFALL.md. That document describes upstream platforms, not this tray build. PowerShell from the extracted source folder with Python 3.12

    py -3.12 -m venv "$env:LOCALAPPDATA\Skylook\engine"
    & "$env:LOCALAPPDATA\Skylook\engine\Scripts\python.exe" -m pip install .
    & "$env:LOCALAPPDATA\Skylook\engine\Scripts\python.exe" -m freefall doctor

Provider credentials must be available to the Skylook process. Verify the provider and screen sharing permissions before Preview. Live permits desktop input. Model fees may apply. Pinned packages and actual live operation have not been tested on Windows. No keys included.
