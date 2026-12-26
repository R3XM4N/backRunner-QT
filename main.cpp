#include <QApplication>
#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QTextEdit>
#include <QFont>
#include <QCheckBox>
#include <atomic>
#include <thread>
// #include <QMessageBox>
// #include <QTimer>

#include "parser.hpp"

// void setTimer(QTimer* tmr, int msec){
//     tmr->setInterval(msec);
// }
// void startSetTimer(){

// }
// int start_macro_thread(std::atomic<bool> &run_flag, std::string text, int fd){
//     if (run_flag.load()) {
//         return -1;
//     }
//     int output;
//     run_flag.store(1);
//     std::thread f();
//     parse_macro(std::ref(text), fd);
//     run_flag.store(0);
//     return output;
// }
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QWidget* window = new QWidget();
    QHBoxLayout* hbox = new QHBoxLayout();
    QVBoxLayout* vbox = new QVBoxLayout();
    QLabel* app_label = new QLabel();
    QTextEdit* txt_edit = new QTextEdit();
    QPushButton* run_btn = new QPushButton();
    QPushButton* stop_btn = new QPushButton();
    QPushButton* kill_btn = new QPushButton();
    QCheckBox* loop_check = new QCheckBox();
    // QTimer* ticker = new QTimer();

    window->setWindowTitle("Back runner QT");
    window->setLayout(vbox);
    app_label->setText("Macro script content:");
    vbox->addWidget(app_label);
    vbox->addWidget(txt_edit);
    vbox->addLayout(hbox);
    loop_check->setText("Loop?");
    loop_check->setCheckState(Qt::CheckState::Unchecked);
    hbox->addWidget(loop_check);
    run_btn->setText("Run");
    hbox->addWidget(run_btn);
    stop_btn->setText("Stop");
    hbox->addWidget(stop_btn);
    kill_btn->setText("Kill");
    hbox->addWidget(kill_btn);
    txt_edit->setText("down a");
    txt_edit->append("wait 10000");
    txt_edit->append("up a");

    std::atomic<bool> running{false};
    std::thread macro_runner;
    std::atomic<int> return_value{0};
    std::atomic<bool> loop_flag{0};

    int fd =  initialize();
    QObject::connect(run_btn, &QPushButton::pressed, window, [&txt_edit, fd, &running, &macro_runner, &return_value, &loop_flag, &loop_check](){
        if (running.load() == 1) {
            return;
        }
        if (macro_runner.joinable()) {
            macro_runner.join();
        }
        running.store(1);
        if (loop_check->isChecked() == Qt::CheckState::Unchecked) {
            loop_flag.store(0);
        }
        else{
            loop_flag.store(1);
        }
        macro_runner = std::thread(parse_macro, txt_edit->toPlainText().toLower().toStdString(), fd, std::ref(running), std::ref(return_value), std::ref(loop_flag));
        // parse_macro(, fd); // NEEDS TO BE RUN A SPERATE THREAD LATER
        // running.store(0);
    });

    // QObject::connect(&app, &QGuiApplication::quitOnLastWindowClosed, window, [window](){
    //     QMessageBox::StandardButton answer = QMessageBox::question(nullptr, "Quit", "Do you want to quit?"){

    //     }
    // });
    // hopefully fix goofy shutting
    QObject::connect(&app, &QGuiApplication::aboutToQuit, [fd](){
        shutdown(fd, SHUT_RDWR);
        close(fd);
    });

    QObject::connect(kill_btn, &QPushButton::pressed, window, [fd](){
        kill_server(fd);
    });

    QObject::connect(stop_btn, &QPushButton::pressed, window, [&loop_flag](){
        loop_flag.store(0);
    });

    // QObject::connect(loop_check, &QCheckBox::checkStateChanged, window, [&loop_check, &loop_flag](){
    //     if (loop_check->checkState() == Qt::CheckState::Unchecked) {
    //         loop_flag.store(0);
    //     }
    //     else if (loop_check->checkState() == Qt::CheckState::Checked || loop_check->checkState() == Qt::CheckState::PartiallyChecked){
    //         loop_flag.store(1);
    //     }
    // });

    // window_2.show();
    window->show();

    return app.exec();
}