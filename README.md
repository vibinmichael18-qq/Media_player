🎵 Qt Music Player

A simple desktop MP3 player built with C++ and Qt 6 (Qt Widgets + Qt Multimedia). It loads every .mp3 file from a folder, plays them in order, and shows the artist name and album cover when the file contains them.

Features
Play / Pause toggle
Next and Previous track buttons (wraps around at both ends)
Auto-plays the next song when the current one ends
Seekable progress slider with current time and total duration
Volume slider with percentage label
Reads MP3 metadata: artist name and embedded album art ("No Album Cover" is shown if none exists)
Tech Stack
Item	Details
Language	C++17
Framework	Qt 6 (widgets, multimedia)
Build system	qmake (MUSIC_PLAYER.pro)
UI	Qt Designer (mainwindow.ui)
Project Structure
MUSIC_PLAYER/
├── MUSIC_PLAYER.pro   # qmake project file
├── main.cpp           # Application entry point
├── mainwindow.h       # MainWindow class declaration
├── mainwindow.cpp     # Player logic (playlist, controls, metadata)
└── mainwindow.ui      # Qt Designer UI layout
Requirements
Qt 6.x (with the Qt Multimedia module installed)
Qt Creator (recommended) or a qmake-capable toolchain
A C++17-compatible compiler (MinGW, MSVC, GCC or Clang)
Getting Started
Clone the repository
bash
git clone https://github.com/<your-username>/<your-repo>.git
cd <your-repo>
Set your music folder. In mainwindow.cpp, inside on_play_button_clicked(), change the path to a folder containing your .mp3 files:
cpp
QDir dir("C:/Users/ADMIN/OneDrive/Desktop/mp3");   // <-- change this
Build and run
Qt Creator: open MUSIC_PLAYER.pro, select a Qt 6 kit, then click Run.
Command line:
bash
qmake MUSIC_PLAYER.pro
make        # or mingw32-make / nmake on Windows
./MUSIC_PLAYER
Usage
Click Play. The first click scans the music folder and starts the first song.
Click Play/Pause to toggle playback.
Use Prev and Next to switch tracks.
Drag the top slider to seek within the song.
Drag the bottom slider to change the volume.
How It Works
QMediaPlayer and QAudioOutput handle playback and sound output.
QDir collects the .mp3 files into a QStringList playlist.
positionChanged and durationChanged update the progress slider and time labels.
metaDataChanged triggers updateMetadata(), which reads the artist and thumbnail image via QMediaMetaData.
mediaStatusChanged starts playback once media is loaded and moves to the next track at the end of a song.
Known Limitations / Future Improvements
The music folder path is hardcoded. A "Choose Folder" button using QFileDialog would make this portable.
The song title label (label_Songname) exists in the UI but is not populated yet.
The volume slider in the .ui file has a minimum of 50, while the code sets the range to 0–100 at runtime.
Possible additions: shuffle, repeat modes, a playlist view, drag-and-drop, and support for more audio formats.
Note on Audio Files

Music files are not included in this repository. Add your own .mp3 files to the folder you configured.

License

Add a license of your choice (for example MIT) and update this section.
