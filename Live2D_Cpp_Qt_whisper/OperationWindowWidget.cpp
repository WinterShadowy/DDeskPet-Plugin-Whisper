
#pragma warning(disable: 4996)

#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QMouseEvent>
#include <QScreen>
#include <QGuiApplication>
#include <QDebug>
#include <QPixmap>
#include <QPainterPath>
#include <QPainter>
#include <QEvent>
#include "OperationWindowWidget.h"

FloatingWindow::FloatingWindow(QWidget* parent)
    : QWidget(parent)
{
    // 无边框、置顶、工具窗口样式；启用透明背景以便圆角视觉
    setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint | Qt::Tool);
    setAttribute(Qt::WA_TranslucentBackground, true);

    // 尺寸与内边距（尽可能紧凑）
    setFixedSize(60, 40);

    // 左侧双击关闭按钮（使用图标）
    m_btnClose = new QPushButton(this);
    m_btnClose->setFixedSize(16, 16);
    m_btnClose->setFlat(true); // 无默认按钮背景
    m_btnClose->setCursor(Qt::PointingHandCursor);
    // 不让按钮填充边框样式（我们在 paintEvent 里绘制背景）
    m_btnClose->setStyleSheet("QPushButton { border: none; padding: 0px; }");

    // 极细竖线分隔
    QLabel* sep = new QLabel(this);
    sep->setFixedSize(1, 20);
    sep->setStyleSheet("background: rgba(255,255,255,0.12); border: none;");

    // 右侧按住按钮（启动服务）
    m_btnAction = new QPushButton(this);
    m_btnAction->setFixedSize(18, 16);
    m_btnAction->setText(QStringLiteral("●"));
    m_btnAction->setCursor(Qt::PointingHandCursor);
    m_btnAction->setStyleSheet(
        "QPushButton { background: #2f7ff6; color: white; border-radius:4px; font-size:11px; padding:0px; }"
        "QPushButton:pressed { background: #1f5fd8; }"
    );

    // 布局：紧凑、内边距 6px
    QHBoxLayout* lay = new QHBoxLayout(this);
    lay->setContentsMargins(6, 6, 6, 6);
    lay->addStretch();
    lay->setSpacing(2);
    lay->addWidget(m_btnClose);
    lay->addWidget(sep);
    lay->addWidget(m_btnAction);
    lay->addStretch();
    setLayout(lay);

    // 计时器：30s single-shot + tick
    m_holdTimer.setSingleShot(true);
    m_holdTimer.setInterval(30 * 1000);
    connect(&m_holdTimer, &QTimer::timeout, this, &FloatingWindow::onHoldTimeout);

    m_holdTick.setInterval(100);
    connect(&m_holdTick, &QTimer::timeout, this, &FloatingWindow::onHoldTick);

    connect(m_btnAction, &QPushButton::pressed, this, &FloatingWindow::onActionPressed);
    connect(m_btnAction, &QPushButton::released, this, &FloatingWindow::onActionReleased);

    // 捕获关闭按钮的双击（QPushButton 没有 doubleClicked 信号）
    m_btnClose->installEventFilter(this);

    // 动画
    m_anim = new QPropertyAnimation(this, "geometry", this);
    m_anim->setEasingCurve(QEasingCurve::InOutCubic);
    m_anim->setDuration(200);

    // 初始位置放右下角
    QScreen* s = QGuiApplication::primaryScreen();
    if (s)
    {
        QRect g = s->availableGeometry();
        move(g.right() - width() - 24, g.bottom() - height() - 48);
    }
    connect(qApp, &QCoreApplication::aboutToQuit, []() {
        // 停止/join 后台线程、关闭 socket、保存状态等
        });
}

FloatingWindow::~FloatingWindow() = default;

void FloatingWindow::SetCloseIcon(const QString& path)
{
    QPixmap p(path);
    if (!p.isNull())
    {
        m_btnClose->setIcon(QIcon(p));
        m_btnClose->setIconSize(m_btnClose->size());
    }
    else
    {
        // 若加载失败，显示一个占位小点
        m_btnClose->setText(QStringLiteral("×"));
    }
}

void FloatingWindow::SetRecorder(SimpleWavRecorder* recorder)
{
    if(recorder != nullptr)
        this->m_recorder = recorder;
    return;
}

void FloatingWindow::SetButtonBkgColor(const QColor& color)
{
    this->m_btnAction->setStyleSheet(
        "QPushButton { background: " + color.name() + "; color: white; border-radius:4px; font-size:11px; padding:0px; }");
    return;
}

void FloatingWindow::SetMainIcon(const QString& path)
{
    QPixmap p(path);
    if (!p.isNull())
    {
        m_mainIcon->setPixmap(p.scaled(m_mainIcon->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
    else
    {
        m_mainIcon->setStyleSheet("background: rgba(255,255,255,0.04); border-radius:3px;");
    }
}

void FloatingWindow::SetButtonable(bool able)
{
    if(able)
    {
        m_btnAction->setEnabled(true);
        m_btnAction->setText(QStringLiteral("●"));

    }
	else
    {
        m_btnAction->setEnabled(false);
		m_btnAction->setText(QStringLiteral("NO"));
    }
}

// 捕获关闭按钮的双击事件
bool FloatingWindow::eventFilter(QObject* watched, QEvent* ev)
{
    if (watched == m_btnClose)
    {
        if (ev->type() == QEvent::MouseButtonDblClick)
        {
            // 停止计时器 / 任何正在运行的周期性任务
            if (m_holdTimer.isActive())
                m_holdTimer.stop();
            if (m_holdTick.isActive())
                m_holdTick.stop();

            // 停止动画（如果需要）
            if (m_anim && m_anim->state() == QAbstractAnimation::Running)
                m_anim->stop();

            // 关闭窗口并退出应用事件循环（返回码 0）
            // 这样会触发 QCoreApplication::aboutToQuit 信号，便于清理其它资源
            close();
            QCoreApplication::exit(0);
            return true; // 表示事件已处理
        }
    }
    return QWidget::eventFilter(watched, ev);
}


// 拖动与交互：非动作按钮区域（或关闭按钮）可拖动
void FloatingWindow::mousePressEvent(QMouseEvent* ev)
{
    if (ev->button() != Qt::LeftButton) 
    {
        QWidget::mousePressEvent(ev);
        return;
    }

    // 如果处于隐藏状态，点击展开
    if (m_hidden)
    {
        expandFromEdge();
        return;
    }

    // 如果按在 action 按钮上，则交给按钮处理（不要当拖动）
    QWidget* child = childAt(ev->pos());
    if (child == m_btnAction || m_btnAction->isAncestorOf(child))
    {
        QWidget::mousePressEvent(ev);
        return;
    }

    // 其余区域（包括关闭按钮）可以拖动
    m_dragging = true;
    m_dragOffset = ev->globalPos() - frameGeometry().topLeft();
    raise();
    ev->accept();
}

void FloatingWindow::mouseMoveEvent(QMouseEvent* ev)
{
    if (!m_dragging)
    {
        QWidget::mouseMoveEvent(ev);
        return;
    }
    move(ev->globalPos() - m_dragOffset);
    ev->accept();
}

void FloatingWindow::mouseReleaseEvent(QMouseEvent* ev)
{
    if (m_dragging && ev->button() == Qt::LeftButton)
    {
        m_dragging = false;
        tryAutoHideIfNearEdge();
        ev->accept();
        return;
    }
    QWidget::mouseReleaseEvent(ev);
}

void FloatingWindow::mouseDoubleClickEvent(QMouseEvent* ev)
{
    // 若双击父窗口空白区，也可以关闭（可选）
    Q_UNUSED(ev);
}

// 绘制圆角背景与细边框
void FloatingWindow::paintEvent(QPaintEvent* ev)
{
    Q_UNUSED(ev);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);

    QColor bg(30, 30, 30, 200);
    QColor border(255, 255, 255, 30);
    const int radius = 8;

    QRectF r = rect();
    QPainterPath path;
    path.addRoundedRect(r, radius, radius);

    p.fillPath(path, bg);

    QPen pen(border);
    pen.setWidthF(1.0);
    p.setPen(pen);
    p.drawPath(path);
}

// 按住 Action 按钮
void FloatingWindow::onActionPressed()
{
    actionStart();

    m_holdExpired = false;
    m_holdElapsedMs = 0;
    m_holdTimer.start();
    m_holdTick.start();
    m_btnAction->setText(QString::number(30));
}

void FloatingWindow::onActionReleased()
{
    if (m_holdExpired)
    {
        m_holdExpired = false;
        m_btnAction->setText(QStringLiteral("●"));
        return;
    }

    if (m_holdTimer.isActive())
        m_holdTimer.stop();
    if (m_holdTick.isActive())
        m_holdTick.stop();
    m_holdElapsedMs = 0;
    m_btnAction->setText(QStringLiteral("●"));
    actionStop();
}

void FloatingWindow::onHoldTick()
{
    m_holdElapsedMs += 100;
    int rem = 30 - (m_holdElapsedMs / 1000);
    if (rem < 0)
        rem = 0;
    m_btnAction->setText(QString::number(rem));
}

void FloatingWindow::onHoldTimeout()
{
    m_holdExpired = true;
    m_holdTick.stop();
    m_btnAction->setText(QStringLiteral("●"));
    actionStop();
}

void FloatingWindow::actionStart()
{
    m_recorder->startRecording();
    return;
}

void FloatingWindow::actionStop()
{
    if(m_recorder != nullptr)
    {
        m_recorder->stopRecording();
    }
    return;
}

// 自动收起判定（用屏幕 availableGeometry 计算，支持多屏）
void FloatingWindow::tryAutoHideIfNearEdge()
{
    const int threshold = 20;
    QRect geom = frameGeometry();

    QScreen* sc = QGuiApplication::screenAt(geom.center());
    if (!sc)
        sc = QGuiApplication::primaryScreen();
    QRect srect = sc->availableGeometry();

    int screenX = srect.x();
    int screenY = srect.y();
    int screenW = srect.width();
    int screenH = srect.height();

    int leftDist = geom.left() - screenX;
    int rightDist = (screenX + screenW) - geom.right();
    int topDist = geom.top() - screenY;
    int bottomDist = (screenY + screenH) - geom.bottom();

    if (leftDist <= threshold)
        hideToEdge(Left);
    else if (rightDist <= threshold)
        hideToEdge(Right);
    else if (topDist <= threshold)
        hideToEdge(Top);
    else if (bottomDist <= threshold)
        hideToEdge(Bottom);
}

FloatingWindow::Edge FloatingWindow::detectNearestEdge() const
{
    QRect geom = frameGeometry();
    QScreen* sc = QGuiApplication::screenAt(geom.center());
    if (!sc)
        sc = QGuiApplication::primaryScreen();
    QRect srect = sc->availableGeometry();

    int screenX = srect.x();
    int screenY = srect.y();
    int screenW = srect.width();
    int screenH = srect.height();

    int leftDist = geom.left() - screenX;
    int rightDist = (screenX + screenW) - geom.right();
    int topDist = geom.top() - screenY;
    int bottomDist = (screenY + screenH) - geom.bottom();

    int minDist = std::min({ leftDist, rightDist, topDist, bottomDist });
    if (minDist == leftDist)
        return Left;
    if (minDist == rightDist)
        return Right;
    if (minDist == topDist)
        return Top;
    return Bottom;
}

// 收起到某个边（只露出 m_tabVisible 像素）
void FloatingWindow::hideToEdge(Edge e)
{
    if (m_hidden)
        return;
    m_savedGeometry = frameGeometry();

    QScreen* sc = QGuiApplication::screenAt(m_savedGeometry.center());
    if (!sc)
        sc = QGuiApplication::primaryScreen();
    QRect srect = sc->availableGeometry();

    const int screenX = srect.x();
    const int screenY = srect.y();
    const int screenW = srect.width();
    const int screenH = srect.height();

    QRect target = m_savedGeometry;
    switch (e)
    {
    case Left:
    {
        int left = screenX - width() + m_tabVisible;
        int top = target.top();
        top = std::clamp(top, screenY + 4, screenY + screenH - height() - 4);
        target.moveLeft(left);
        target.moveTop(top);
        break;
    }
    case Right:
    {
        int left = screenX + screenW - m_tabVisible;
        int top = target.top();
        top = std::clamp(top, screenY + 4, screenY + screenH - height() - 4);
        target.moveLeft(left);
        target.moveTop(top);
        break;
    }
    case Top:
    {
        int top = screenY - height() + m_tabVisible;
        int left = target.left();
        left = std::clamp(left, screenX + 4, screenX + screenW - width() - 4);
        target.moveTop(top);
        target.moveLeft(left);
        break;
    }
    case Bottom:
    {
        int top = screenY + screenH - m_tabVisible;
        int left = target.left();
        left = std::clamp(left, screenX + 4, screenX + screenW - width() - 4);
        target.moveLeft(left);
        target.moveTop(top);
        break;
    }
    default:
        return;
    }

    animateTo(target);
    m_hidden = true;
    m_hiddenEdge = e;
}

// 展开回收起前的位置（或兜底位置）
void FloatingWindow::expandFromEdge()
{
    if (!m_hidden)
        return;

    QRect target;
    if (m_savedGeometry.isValid())
    {
        target = m_savedGeometry;
        // 约束到当前屏幕可视区域（防止屏幕配置变动后出界）
        QScreen* sc = QGuiApplication::screenAt(target.center());
        if (!sc)
            sc = QGuiApplication::primaryScreen();
        QRect srect = sc->availableGeometry();
        if (target.left() < srect.left())
            target.moveLeft(srect.left() + 8);
        if (target.right() >
            srect.right()) target.moveLeft(srect.right() - target.width() - 8);
        if (target.top() < srect.top())
            target.moveTop(srect.top() + 8);
        if (target.bottom() >
            srect.bottom()) target.moveTop(srect.bottom() - target.height() - 8);
    }
    else
    {
        // 兜底放角落
        QScreen* sc = QGuiApplication::primaryScreen();
        QRect srect = sc->availableGeometry();
        switch (m_hiddenEdge)
        {
        case Left:
            target = QRect(srect.left() + 12, srect.bottom() - height() - 40, width(), height());
            break;
        case Right:
            target = QRect(srect.right() - width() - 12, srect.bottom() - height() - 40, width(), height());
            break;
        case Top:
            target = QRect(srect.right() - width() - 12, srect.top() + 12, width(), height());
            break;
        case Bottom:
            target = QRect(srect.right() - width() - 12, srect.bottom() - height() - 12, width(), height());
            break;
        default:
            target = QRect(srect.right() - width() - 12, srect.bottom() - height() - 40, width(), height());
            break;
        }
    }

    animateTo(target);
    m_hidden = false;
    m_hiddenEdge = None;
}

void FloatingWindow::animateTo(const QRect& geom, int msec)
{
    if (m_anim->state() == QAbstractAnimation::Running)
        m_anim->stop();
    m_anim->setDuration(msec);
    m_anim->setStartValue(frameGeometry());
    m_anim->setEndValue(geom);
    m_anim->start();
}