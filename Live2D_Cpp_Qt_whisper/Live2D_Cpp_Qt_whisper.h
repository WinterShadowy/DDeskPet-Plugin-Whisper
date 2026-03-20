#pragma once

#include <QtWidgets/QWidget>
#include "ui_Live2D_Cpp_Qt_whisper.h"

QT_BEGIN_NAMESPACE
namespace Ui { class Live2D_Cpp_Qt_whisperClass; };
QT_END_NAMESPACE

class Live2D_Cpp_Qt_whisper : public QWidget
{
    Q_OBJECT

public:
    Live2D_Cpp_Qt_whisper(QWidget *parent = nullptr);
    ~Live2D_Cpp_Qt_whisper();

private:
    Ui::Live2D_Cpp_Qt_whisperClass *ui;
};

