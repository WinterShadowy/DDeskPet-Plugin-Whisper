#include "Live2D_Cpp_Qt_whisper.h"

Live2D_Cpp_Qt_whisper::Live2D_Cpp_Qt_whisper(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Live2D_Cpp_Qt_whisperClass())
{
    ui->setupUi(this);
}

Live2D_Cpp_Qt_whisper::~Live2D_Cpp_Qt_whisper()
{
    delete ui;
}