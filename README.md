# DMusicPak Creator CLI

<div align="center">

A beautiful, cross-platform command-line tool for creating and managing DMusicPak music packages.

[![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey.svg)]()
[![C++11](https://img.shields.io/badge/C++-11-blue.svg)]()

</div>

## ✨ Features

- 🎨 **Beautiful Terminal UI** - Colorful, intuitive interface with icons and animations
- 🪄 **Step-by-Step Wizard** - Guided package creation process
- 📦 **Complete Package Management** - Create, view, and extract packages
- 🎵 **Multi-Format Support** - Audio, lyrics (LRC/SRT/ASS), and cover art
- 🌍 **Cross-Platform** - Works seamlessly on Windows, Linux, and macOS
- ⚡ **Fast & Lightweight** - No unnecessary dependencies

## 📸 Screenshots

```
[1/5] Enter Music Metadata
────────────────────────────────────────────────────────────
→ Song Title: My Amazing Song
→ Artist Name: My Band
→ Duration in seconds [180]: 210
✓ Metadata saved successfully!

[2/5] Add Audio File
────────────────────────────────────────────────────────────
→ Do you want to add an audio file? [Y/n]: y
→ Audio file path: song.mp3
✓ Audio file added (8.5 MB)
```

## 🚀 Quick Start

### Prerequisites

- CMake 3.15 or higher
- C++11 compatible compiler
- DMusicPak library (must be installed first)

### Building

1. **Clone or download this project**

```bash
cd dmusicpak-cli
```

2. **Build the project**

**Linux/macOS:**
```bash
chmod +x build.sh
./build.sh
```

**Windows (PowerShell):**
```powershell
.\build.ps1
```

**Manual build:**
```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build .
```

3. **Run the application**

```bash
./build/bin/dmusicpak-cli
```

Or install system-wide:
```bash
cd build
sudo cmake --install .
dmusicpak-cli
```

## 📖 Usage

### Interactive Mode

Simply run the program to enter interactive mode:

```bash
dmusicpak-cli
```

You'll be presented with a menu:

```
Main Menu
─────────────────────────────────────────
  1. ♫ Create New Package (Step-by-Step)
  2. ℹ View Package Info
  3. 📁 Extract Package Contents
  4. ★ About
  5. ✗ Exit
```

### Command-Line Mode

View a package directly:

```bash
dmusicpak-cli mymusic.dmusicpak
```

## 🎯 Features in Detail

### 1. Create New Package (Step-by-Step)

The wizard guides you through 5 simple steps:

**Step 1: Metadata**
- Enter song title, artist, album, genre
- Set duration, bitrate, sample rate
- Add comments

**Step 2: Audio File**
- Add MP3, FLAC, or other audio formats
- Automatic file size detection
- Optional step

**Step 3: Lyrics**
- Support for multiple formats:
  - LRC (ESLyric Enhanced)
  - LRC (Word-by-Word)
  - LRC (Line-by-Line)
  - SRT (SubRip)
  - ASS (Advanced SubStation Alpha)
- Optional step

**Step 4: Cover Art**
- Add JPEG, PNG, WebP, or BMP images
- Specify image dimensions
- Optional step

**Step 5: Save**
- Choose output filename
- Automatic package creation
- File size summary

### 2. View Package Info

Display comprehensive information about a package:

```
📀 METADATA
────────────────────────────────────────────────────────────
  Title: My Amazing Song
  Artist: My Band
  Album: Greatest Hits
  Duration: 3:30
  Bitrate: 320 kbps
  Sample Rate: 44100 Hz

🎵 AUDIO
────────────────────────────────────────────────────────────
  Source File: song.mp3
  Size: 8.5 MB

📝 LYRICS
────────────────────────────────────────────────────────────
  Format: LRC (Line-by-Line)
  Size: 2.3 KB

🖼️  COVER ART
────────────────────────────────────────────────────────────
  Format: JPEG
  Dimensions: 1000x1000
  Size: 245.7 KB
```

### 3. Extract Package Contents

Extract all components from a package:

```
→ Package filename: mymusic.dmusicpak
→ Output directory: ./extracted

✓ Extracted: ./extracted/song.mp3
✓ Extracted: ./extracted/lyrics.lrc
✓ Extracted: ./extracted/cover.jpg

✓ Extraction complete! 3 file(s) extracted.
```

## 🎨 UI Elements

The CLI uses beautiful terminal graphics:

- ✓ Success indicators
- ✗ Error indicators  
- ⚠ Warnings
- ℹ Information
- → Input prompts
- [n/m] Step indicators
- Progress bars
- Colored text and boxes
- Unicode box drawing characters

## 🔧 Configuration

### Specifying DMusicPak Library Location

If the DMusicPak library is not in a standard location, you can specify its path:

```bash
cmake .. -DDMUSICPAK_ROOT=/path/to/dmusicpak
```

Or set the environment variable:

```bash
export DMUSICPAK_ROOT=/path/to/dmusicpak
cmake ..
```

### Build Options

```bash
cmake .. \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_INSTALL_PREFIX=/usr/local
```

## 🐛 Troubleshooting

### "DMusicPak library not found"

Make sure the DMusicPak library is installed. The CLI looks in these locations:
- `/usr/local`
- `/usr`
- `../dmusicpak`
- `../DMusicPakCPP`
- `$HOME/dmusicpak`

Install DMusicPak first:
```bash
cd /path/to/DMusicPakCPP
./build.sh
cd build
sudo cmake --install .
```

### Colors not showing on Windows

Run from Windows Terminal, PowerShell, or ConEmu for best results. Legacy cmd.exe has limited support.

### UTF-8 characters not displaying

Ensure your terminal supports UTF-8. On Windows, the program automatically enables UTF-8 mode.

## 📝 Examples

### Create a Complete Package

```bash
$ dmusicpak-cli

Main Menu
  1. ♫ Create New Package (Step-by-Step)
  ...

→ Select option: 1

[1/5] Enter Music Metadata
→ Song Title: Summer Vibes
→ Artist Name: The Beach Band
→ Album Name: Coastal Dreams
→ Duration in seconds: 195
✓ Metadata saved successfully!

[2/5] Add Audio File
→ Do you want to add an audio file? [Y/n]: y
→ Audio file path: summer.mp3
✓ Audio file added (7.8 MB)

[3/5] Add Lyrics
→ Do you want to add lyrics? [y/N]: y
→ Select lyrics format:
  1. LRC (Line-by-Line)
  ...
→ Lyrics file path: summer.lrc
✓ Lyrics added (1.9 KB)

[4/5] Add Cover Art
→ Do you want to add cover art? [y/N]: y
→ Cover image path: cover.jpg
✓ Cover art added (156.2 KB)

[5/5] Save Package
→ Output filename [Summer Vibes.dmusicpak]: 
✓ Package created successfully!
  Output file: Summer Vibes.dmusicpak
  File size: 8.0 MB
```

### View Package Information

```bash
$ dmusicpak-cli "Summer Vibes.dmusicpak"

♫ Summer Vibes - The Beach Band

Press Enter to continue to main menu...

Main Menu
  2. ℹ View Package Info
  ...
```

## 🤝 Contributing

Contributions are welcome! Feel free to:

- Report bugs
- Suggest features
- Submit pull requests
- Improve documentation

## 📄 License

This project is part of the DMusicPak ecosystem and follows the same MIT License.

## 🙏 Acknowledgments

- Built with the DMusicPak C/C++ library
- Inspired by modern CLI tools
- Uses ANSI escape codes for beautiful terminal output

## 📞 Support

- 📧 Email: 1067823908@qq.com
- 🐛 Issues: Submit to the DMusicPak repository
- 💬 Discussions: GitHub Discussions

---

<div align="center">

**Made with ❤️ by 64Hz Games**

*Create beautiful music packages with style!*

</div>