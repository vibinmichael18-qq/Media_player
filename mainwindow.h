#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QStringList>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:

    void on_play_button_clicked(bool checked);

    void on_Next_clicked();

    void on_Prev_Button_clicked();

    void on_horizontalSlider_sliderMoved(int position);

    void on_horizontalSlider_2_sliderMoved(int position);

private:

    Ui::MainWindow *ui;

    QMediaPlayer *player;
    QAudioOutput *audioOutput;

    QStringList playlist;
    int currentIndex;

    void loadSong(int index);

    void playNext();

    void playPrevious();

    void updateMetadata();

    QString formatTime(qint64 milliseconds);
};

#endif // MAINWINDOW_H