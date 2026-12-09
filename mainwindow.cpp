#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QFileDialog>
#include <QMediaMetaData>
#include <QImage>
#include <QPixmap>
#include <QUrl>
#include <QDir>
#include <QSlider>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Create media player
    player = new QMediaPlayer(this);

    // Create audio output
    audioOutput = new QAudioOutput(this);

    player->setAudioOutput(audioOutput);

    currentIndex = 0;

    // Volume slider (bottom)
    ui->horizontalSlider_2->setRange(0, 100);
    ui->horizontalSlider_2->setValue(50);

    audioOutput->setVolume(0.5);
    ui->Volume_label->setText("50%");

    // Music progress slider (top)
    ui->horizontalSlider->setRange(0, 0);

    // Update music position
    connect(player, &QMediaPlayer::positionChanged,
            this, [this](qint64 position)
            {
                ui->horizontalSlider->setValue(position);

                ui->label_currentTime->setText(
                    formatTime(position)
                    );
            });

    // Update total song duration
    connect(player, &QMediaPlayer::durationChanged,
            this, [this](qint64 duration)
            {
                ui->horizontalSlider->setRange(0, duration);

                ui->label_totalTime->setText(
                    formatTime(duration)
                    );
            });

    // Read song metadata
    connect(player, &QMediaPlayer::metaDataChanged,
            this, &MainWindow::updateMetadata);

    // Automatically play next song
    connect(player, &QMediaPlayer::mediaStatusChanged,
            this, [this](QMediaPlayer::MediaStatus status)
            {
                if (status == QMediaPlayer::LoadedMedia)
                {
                    player->play();
                }
                else if (status == QMediaPlayer::EndOfMedia)
                {
                    playNext();
                }
            });
}


// Destructor
MainWindow::~MainWindow()
{
    delete ui;
}


// Play and Pause button
void MainWindow::on_play_button_clicked(bool checked)
{
    Q_UNUSED(checked);

    // Load songs if playlist is empty
    if (playlist.isEmpty())
    {
        QDir dir("C:/Users/ADMIN/OneDrive/Desktop/mp3");

        QStringList filters;
        filters << "*.mp3";

        playlist = dir.entryList(filters, QDir::Files);

        // Convert filenames into full paths
        for (int i = 0; i < playlist.size(); i++)
        {
            playlist[i] = dir.absoluteFilePath(playlist[i]);
        }

        if (playlist.isEmpty())
        {
            return;
        }

        currentIndex = 0;

        loadSong(currentIndex);

        return;
    }

    // Pause or Play
    if (player->playbackState() ==
        QMediaPlayer::PlayingState)
    {
        player->pause();

        ui->play_button->setText("Play");
    }
    else
    {
        player->play();

        ui->play_button->setText("Pause");
    }
}


// Load song
void MainWindow::loadSong(int index)
{
    if (index < 0 || index >= playlist.size())
    {
        return;
    }

    currentIndex = index;

    // Clear previous song information
    ui->label_Artist->setText("Loading...");
    ui->label_Image->clear();

    ui->label_currentTime->setText("00:00");
    ui->label_totalTime->setText("00:00");

    ui->horizontalSlider->setValue(0);

    // Load selected song
    player->setSource(
        QUrl::fromLocalFile(playlist.at(currentIndex))
        );



    ui->play_button->setText("Pause");
}


// Next button
void MainWindow::on_Next_clicked()
{
    playNext();
}


// Play next song
void MainWindow::playNext()
{
    if (playlist.isEmpty())
    {
        return;
    }

    currentIndex++;

    if (currentIndex >= playlist.size())
    {
        currentIndex = 0;
    }

    loadSong(currentIndex);
}


// Previous button
void MainWindow::on_Prev_Button_clicked()
{
    playPrevious();
}


// Play previous song
void MainWindow::playPrevious()
{
    if (playlist.isEmpty())
    {
        return;
    }

    currentIndex--;

    if (currentIndex < 0)
    {
        currentIndex = playlist.size() - 1;
    }

    loadSong(currentIndex);
}


// Music progress slider
void MainWindow::on_horizontalSlider_sliderMoved(int position)
{
    player->setPosition(position);
}


// Volume slider
// Display volume percentage


// Volume slider
void MainWindow::on_horizontalSlider_2_sliderMoved(int position)
{
    audioOutput->setVolume(position / 100.0);

    ui->Volume_label->setText(
        QString::number(position) + "%"
        );
}


// Read MP3 metadata and album picture
void MainWindow::updateMetadata()
{
    QMediaMetaData metadata = player->metaData();

    // Get artist name
    QStringList artists = metadata.value(
                                      QMediaMetaData::ContributingArtist
                                      ).toStringList();

    QString artist = artists.join(", ");

    if (artist.isEmpty())
    {
        artist = "Unknown Artist";
    }

    ui->label_Artist->setText(artist);


    // Get album cover picture
    QImage image = metadata.value(
                               QMediaMetaData::ThumbnailImage
                               ).value<QImage>();

    if (!image.isNull())
    {
        ui->label_Image->setPixmap(
            QPixmap::fromImage(image).scaled(
                ui->label_Image->size(),
                Qt::KeepAspectRatio,
                Qt::SmoothTransformation
                )
            );
    }
    else
    {
        ui->label_Image->setText("No Album Cover");
    }
}


// Convert milliseconds into minutes and seconds
QString MainWindow::formatTime(qint64 milliseconds)
{
    int seconds = milliseconds / 1000;

    int minutes = seconds / 60;

    seconds = seconds % 60;

    return QString("%1:%2")
        .arg(minutes, 2, 10, QChar('0'))
        .arg(seconds, 2, 10, QChar('0'));
}