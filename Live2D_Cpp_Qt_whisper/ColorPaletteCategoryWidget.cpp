#include "ColorPaletteCategoryWidget.h"
#include <QSlider>
#include <QSpinBox>
#include <QPushButton>
#include <QLabel>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QStyle>

ColorPaletteCategoryWidget::ColorPaletteCategoryWidget(QWidget* parent)
    : QWidget(parent)
{
    m_rgb[0] = m_rgb[1] = m_rgb[2] = 128; // 初始灰
    m_rx.setPattern(R"(^#?[0-9A-Fa-f]{6}$)");

    // 垂直布局：放 RGB 三行
    QVBoxLayout* vLay_Palette = new QVBoxLayout();
    vLay_Palette->setSpacing(6);
    vLay_Palette->setContentsMargins(0, 0, 0, 0);

    // 先加弹性空间，使控件垂直居中（可选）
    // R/G/B
    vLay_Palette->addWidget(BuildRow(0, "R", 255, 100));
    vLay_Palette->addWidget(BuildRow(1, "G", 255, 100));
    vLay_Palette->addWidget(BuildRow(2, "B", 255, 100));
    vLay_Palette->addStretch();

    // 外层水平布局：左侧是 paletteWidget（可伸缩），右侧是 preview（固定）
    QHBoxLayout* hLay_Preview = new QHBoxLayout(this);
    hLay_Preview->setContentsMargins(9, 9, 9, 9);
    hLay_Preview->setSpacing(8);
    hLay_Preview->addLayout(vLay_Palette, 7); // 给 paletteWidget 一个伸缩因子，使其占用可用宽度
    hLay_Preview->addWidget(BuildColorSetting(), 3);
    UpdateColor();
    UpdateColorHexEdit();
    QVBoxLayout* vLay_Preview = new QVBoxLayout();
	vLay_Preview->addLayout(hLay_Preview);
    vLay_Preview->addStretch();
}

void ColorPaletteCategoryWidget::SetColor(QColor color)
{
    m_rgb[0] = color.red();
	m_rgb[1] = color.green();
	m_rgb[2] = color.blue();
	UpdateColor();
	UpdateColorHexEdit();
}

void ColorPaletteCategoryWidget::SetHex(const QString& hex)
{
    QString h = hex.trimmed();
    if (!m_rx.match(h).hasMatch()) 
        return;
    if (!h.startsWith('#')) 
        h.prepend('#');
    m_Edit_Hex->setText(h.toUpper());

    // 拆 RGB
    int r = h.mid(1, 2).toInt(nullptr, 16);
    int g = h.mid(3, 2).toInt(nullptr, 16);
    int b = h.mid(5, 2).toInt(nullptr, 16);
    emit rgbChanged(r, g, b);
	m_rgb[0] = r;
	m_rgb[1] = g;
	m_rgb[2] = b;
    UpdateColor();
}

QWidget* ColorPaletteCategoryWidget::BuildRow(int idx, const QString& label, int max, int init)
{
    // 注意：不要把 widgetBuffer 的 parent 设为 this（避免子控件被错误归属）
    QWidget* widgetBuffer = new QWidget();

    // 初始化 rgb 数值（如果之前在 ctor 已赋值，这里也可以不赋）
    m_rgb[idx] = init;

    // 标签（父对象设为 widgetBuffer）
    m_label[idx] = new QLabel(label, widgetBuffer);
    m_label[idx]->setFixedWidth(15);
    m_label[idx]->setAlignment(Qt::AlignRight | Qt::AlignVCenter);

    // - 按钮
    m_minus[idx] = new QPushButton("-", widgetBuffer);
    m_minus[idx]->setFixedSize(22, 22);

    // 滑块
    m_slider[idx] = new QSlider(Qt::Horizontal, widgetBuffer);
    m_slider[idx]->setRange(0, max);
    m_slider[idx]->setValue(init);
    connect(m_slider[idx], &QSlider::valueChanged, this, &ColorPaletteCategoryWidget::onSliderMoved);

    // + 按钮
    m_plus[idx] = new QPushButton("+", widgetBuffer);
    m_plus[idx]->setFixedSize(22, 22);

    // 数值框
    m_spin[idx] = new QSpinBox(widgetBuffer);
    m_spin[idx]->setRange(0, max);
    m_spin[idx]->setValue(init);
    m_spin[idx]->setFixedWidth(80);
    connect(m_spin[idx], QOverload<int>::of(&QSpinBox::valueChanged),
        this, &ColorPaletteCategoryWidget::onSpinBoxChanged);

    // 按钮点击连接
    connect(m_minus[idx], &QPushButton::clicked, this, &ColorPaletteCategoryWidget::onMinusClicked);
    connect(m_plus[idx], &QPushButton::clicked, this, &ColorPaletteCategoryWidget::onPlusClicked);

    // 一行布局：让 slider 占用剩余空间
    QHBoxLayout* row = new QHBoxLayout(widgetBuffer);
    row->setContentsMargins(0, 0, 0, 0);
    row->setSpacing(4);
    row->addWidget(m_label[idx]);
    row->addWidget(m_minus[idx]);
    row->addWidget(m_slider[idx], 1); // slider 可伸缩
    row->addWidget(m_plus[idx]);
    row->addWidget(m_spin[idx]);

    // widgetBuffer 的 layout 已经设置为 row（通过构造），返回 widgetBuffer
    return widgetBuffer;
}

QWidget* ColorPaletteCategoryWidget::BuildColorSetting()
{
    QWidget* widgetBuffer = new QWidget();

    // 颜色预览，右侧显示（竖条）
    m_preview = new QLabel();
    m_preview->setFixedSize(140, 35);
    m_preview->setAlignment(Qt::AlignCenter);
    m_preview->setStyleSheet("border: 1px solid #999; border-radius: 4px;");
    
    // 颜色十六进制展示
    m_Edit_Hex = new QLineEdit();
	m_Edit_Hex->setFixedSize(70, 30);
    m_Edit_Hex->setAlignment(Qt::AlignCenter);
    m_Edit_Hex->setStyleSheet("border: 1px solid #999; border-radius: 4px;");
    m_btn_useEditColor = new QPushButton();
	m_btn_useEditColor->setFixedSize(65, 30);
	m_btn_useEditColor->setStyleSheet(R"(
    QPushButton {
        color: #2f7ff6;
        background: white;
        border: 1px solid #2f7ff6;
        border-radius: 6px;
    }
    QPushButton:hover {
        color: white;
        background: #2f7ff6;
    }
    QPushButton:pressed {
        background: #1f5fd8;
    }
)");
    connect(m_btn_useEditColor, &QPushButton::clicked, this, [=]() {
        QString hex = m_Edit_Hex->text();
        SetHex(hex);
        ConfigManager::instance().SetRecorderButtonBkgColor(m_rgb[0], m_rgb[1], m_rgb[2]);
        });
    m_btn_useEditColor->setText("使用并保存");

    QHBoxLayout* hLay_SetColor = new QHBoxLayout();
    hLay_SetColor->setContentsMargins(0, 0, 0, 0);
	hLay_SetColor->addWidget(m_Edit_Hex, 6);
	hLay_SetColor->addWidget(m_btn_useEditColor, 4);
    hLay_SetColor->addStretch();

    QVBoxLayout* vLay_Color = new QVBoxLayout(widgetBuffer);
	vLay_Color->setContentsMargins(0, 0, 0, 0);
	vLay_Color->addWidget(m_preview);
	vLay_Color->addLayout(hLay_SetColor);
    vLay_Color->addStretch();
    connect(this, &ColorPaletteCategoryWidget::rgbChanged, this, &ColorPaletteCategoryWidget::UpdateSlider);
    connect(this, &ColorPaletteCategoryWidget::rgbChanged, this, &ColorPaletteCategoryWidget::UpdateSpin);
    return widgetBuffer;
}

/*---------- 同步逻辑 ----------*/
void ColorPaletteCategoryWidget::onSliderMoved(int value)
{
    int idx = sender() == m_slider[0] ? 0 : (sender() == m_slider[1] ? 1 : 2);
    m_spin[idx]->setValue(value);
    m_rgb[idx] = value;
    UpdateColor();
    UpdateColorHexEdit();
}

void ColorPaletteCategoryWidget::onSpinBoxChanged(int value)
{
    int idx = sender() == m_spin[0] ? 0 : (sender() == m_spin[1] ? 1 : 2);
    m_slider[idx]->setValue(value);
    m_rgb[idx] = value;
    UpdateColor();
    UpdateColorHexEdit();
}

void ColorPaletteCategoryWidget::onPlusClicked()
{
    int idx = sender() == m_plus[0] ? 0 : (sender() == m_plus[1] ? 1 : 2);
    m_spin[idx]->setValue(qMin(255, m_spin[idx]->value() + 1));
}

void ColorPaletteCategoryWidget::onMinusClicked()
{
    int idx = sender() == m_minus[0] ? 0 : (sender() == m_minus[1] ? 1 : 2);
    m_spin[idx]->setValue(qMax(0, m_spin[idx]->value() - 1));
}

void ColorPaletteCategoryWidget::onTextChanged(const QString& text)
{
    if (text.isEmpty()) 
        return;
    if (!m_rx.match(text).hasMatch()) 
    {
        // 非法字符，回退到上一个合法值
        blockSignals(true);
        m_Edit_Hex->setText("#000000");
        blockSignals(false);
        return;
    }
    SetHex(text);   // 合法则同步拆 RGB
}

void ColorPaletteCategoryWidget::UpdateSlider(int r, int g, int b)
{
    m_slider[0]->setValue(r);
	m_slider[1]->setValue(g);
	m_slider[2]->setValue(b);
    return;
}

void ColorPaletteCategoryWidget::UpdateSpin(int r, int g, int b)
{
    m_spin[0]->setValue(r);
	m_spin[1]->setValue(g);
	m_spin[2]->setValue(b);
    return;
}

void ColorPaletteCategoryWidget::UpdateColor()
{
    QColor c(m_rgb[0], m_rgb[1], m_rgb[2]);
    m_preview->setStyleSheet(QString("background:%1; border:1px solid #999; border-radius:4px;").arg(c.name()));
    emit colorChanged(c);
}

void ColorPaletteCategoryWidget::UpdateColorHexEdit()
{
    SetHex(rgbToHex(m_rgb[0], m_rgb[1], m_rgb[2]));
    return;
}

QString ColorPaletteCategoryWidget::rgbToHex(int r, int g, int b)
{
    return QString("#%1%2%3")
        .arg(qBound(0, r, 255), 2, 16, QChar('0'))
        .arg(qBound(0, g, 255), 2, 16, QChar('0'))
        .arg(qBound(0, b, 255), 2, 16, QChar('0'))
        .toUpper();   // 小写去掉 .toUpper()
}
