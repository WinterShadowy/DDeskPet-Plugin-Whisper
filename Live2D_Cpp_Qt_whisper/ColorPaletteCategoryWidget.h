#pragma once
#include <QWidget>
#include <QColor>
#include <QLineEdit>
#include <QRegularExpression>
#include "ConfigManager.h"

class QSlider;
class QSpinBox;
class QPushButton;
class QLabel;

class ColorPaletteCategoryWidget : public QWidget
{
    Q_OBJECT
public:
    explicit ColorPaletteCategoryWidget(QWidget* parent = nullptr);
    // 初始化RGB
    void SetColor(QColor color);
    // 设置颜色
    void SetHex(const QString& hex);
signals:
    void colorChanged(QColor color);
    void rgbChanged(int r, int g, int b);
private slots:
    void onSliderMoved(int value);
    void onSpinBoxChanged(int value);
    void onPlusClicked();
    void onMinusClicked();
    void onTextChanged(const QString& text);
    void UpdateSlider(int r, int g, int b);
    void UpdateSpin(int r, int g, int b);
private:
    QWidget* BuildRow(int index, const QString& label, int max, int init);
    QWidget* BuildColorSetting();
    void UpdateColor();
    void UpdateColorHexEdit();
    
    QString rgbToHex(int r, int g, int b);
private:
    QSlider* m_slider[3];
    QSpinBox* m_spin[3];
    QPushButton* m_plus[3];
    QPushButton* m_minus[3];
    QPushButton* m_btn_useEditColor = nullptr;
    QLabel* m_label[3];
    QLabel* m_preview = nullptr;
    QLabel* m_hexLabel = nullptr;
    QLineEdit* m_Edit_Hex = nullptr;
    int m_rgb[3];
    QRegularExpression m_rx;
};