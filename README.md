🎵 Qt MP3 Music Player

A desktop MP3 Music Player built with C++ and Qt 6. It loads songs from a folder, plays them back-to-back, and displays the artist name, album cover, progress, and volume in a clean, simple interface.

📋 Table of Contents
Overview
Features
Technologies Used
Project Structure
Getting Started
Usage
How It Works
Challenges & Learnings
Future Enhancements
Author
📖 Overview

This project is a lightweight desktop music player built with the Qt Widgets and Qt Multimedia modules. On start, it scans a music folder for .mp3 files, builds a playlist, and plays through it automatically. Song metadata such as the artist and embedded album art is read directly from the MP3 file and shown in the UI. The interface is designed with Qt Designer, and the project is built using qmake.

✨ Features
▶️ Play / Pause — Toggle playback with a single button
⏭️ Next / Previous — Switch tracks, wrapping around at both ends of the playlist
🔁 Auto-Play Next Song — Moves to the next track automatically when a song finishes
⏱️ Progress Slider — Seek anywhere in the song, with current time and total duration shown
🔊 Volume Control — Adjustable volume slider with percentage label
🎤 Artist Info — Reads the artist name from the MP3 metadata
🖼️ Album Cover — Displays embedded album art, or "No Album Cover" if none is found
📂 Automatic Playlist — Loads all .mp3 files from a folder
🛠️ Technologies Used
Language: C++17
Framework: Qt 6 (Widgets, Multimedia)
Build System: qmake
UI Design: Qt Designer (.ui file)
IDE: Qt Creator
Audio Format: MP3
📂 Project Structure
MUSIC_PLAYER/
├── MUSIC_PLAYER.pro    # qmake project file
├── main.cpp            # Application entry point
├── mainwindow.h        # MainWindow class declaration
├── mainwindow.cpp      # Player logic: playlist, controls, metadata
├── mainwindow.ui       # Qt Designer UI layout
└── README.md
🚀 Getting Started
Prerequisites
Qt 6.x with the Qt Multimedia module installed
Qt Creator (recommended)
A C++17-compatible compiler (MinGW, MSVC, GCC or Clang)
A folder containing some .mp3 files
Installation & Running
bash
# 1. Clone the repository
git clone https://github.com/<your-username>/<your-repo>.git
cd <your-repo>

# 2. Open MUSIC_PLAYER.pro in Qt Creator and select a Qt 6 kit
#    (or build from the command line)
qmake MUSIC_PLAYER.pro
make            # use mingw32-make or nmake on Windows

# 3. Run the application
./MUSIC_PLAYER
⚠️ Set Your Music Folder

In mainwindow.cpp, inside on_play_button_clicked(), change the folder path to your own:

cpp
QDir dir("C:/Users/ADMIN/OneDrive/Desktop/mp3");   // change this path
💻 Usage
Launch the application.
Click Play. The player scans your music folder and starts the first song.
Click Pause / Play to control playback.
Use Prev and Next to change songs.
Drag the top slider to seek within the current song.
Drag the bottom slider to adjust the volume.
The artist name and album cover update automatically for each song.
⚙️ How It Works
Playlist Creation
QDir scans the music folder for *.mp3 files and stores their full paths in a QStringList.
Playback
QMediaPlayer plays the selected file, and QAudioOutput handles the sound output and volume.
Progress & Time
The positionChanged and durationChanged signals update the progress slider and the mm:ss time labels.
Metadata
The metaDataChanged signal triggers updateMetadata(), which reads the artist and thumbnail image using QMediaMetaData.
Auto-Advance
The mediaStatusChanged signal starts playback once media is loaded and calls playNext() when a song ends.
🧩 Challenges & Learnings
Qt Signals & Slots: Connected media player events to UI updates using signals, slots, and lambda functions.
Real-Time UI Sync: Kept the progress slider, time labels, and playback position in sync while the song plays and the user seeks.
Metadata Handling: Extracted artist names and album art from MP3 files using QMediaMetaData and scaled images to fit the UI.
Playlist Navigation: Implemented next/previous logic with wrap-around so playback never stops at either end of the list.
Qt 6 Multimedia: Learned the Qt 6 QMediaPlayer and QAudioOutput model, which separates playback from audio output.
🔮 Future Enhancements
Add a Choose Folder button using QFileDialog instead of a hardcoded path
Display the song title (the title label is already in the UI)
Add shuffle and repeat modes
Show a playlist view to pick any song directly
Support drag and drop and more audio formats (WAV, FLAC, OGG)
Add a dark theme and a mute button
