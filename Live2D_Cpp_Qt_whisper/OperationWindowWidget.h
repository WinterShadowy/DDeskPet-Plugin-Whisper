#pragma once

#include <QWidget>
#include <QPoint>
#include <QTimer>
#include <QPropertyAnimation>
#include "QAppRecorder.h"

class QLabel;
class QPushButton;

class FloatingWindow : public QWidget
{
    Q_OBJECT
public:
    explicit FloatingWindow(QWidget* parent = nullptr);
    ~FloatingWindow() override;

    // 设置左侧双击关闭按钮的图标（文件路径）
    void SetCloseIcon(const QString& path);

    void SetRecorder(SimpleWavRecorder* recorder);
    // 设置按钮的背景颜色
    void SetButtonBkgColor(const QColor& color);
    // 设置中间（可选）图标，如果不需要可以不调用
    void SetMainIcon(const QString& path);

	// 设置按钮是否可用（同时会改变外观）
    void SetButtonable(bool able);

protected:
    // 界面事件
    void mousePressEvent(QMouseEvent* ev) override;
    void mouseMoveEvent(QMouseEvent* ev) override;
    void mouseReleaseEvent(QMouseEvent* ev) override;
    void mouseDoubleClickEvent(QMouseEvent* ev) override;
    void paintEvent(QPaintEvent* ev) override;

    // 用于捕获关闭按钮的双击事件
    bool eventFilter(QObject* watched, QEvent* ev) override;

private slots:
    // 按钮事件
    void onActionPressed();
    void onActionReleased();
    void onHoldTick();    // 更新倒计时显示
    void onHoldTimeout(); // 30s 到达

private:
    enum Edge { None, Left, Right, Top, Bottom };

    // 自动收起/展开逻辑
    void tryAutoHideIfNearEdge();
    void hideToEdge(Edge e);
    void expandFromEdge();
    Edge detectNearestEdge() const;
    void animateTo(const QRect& geom, int msec = 200);

    // 模拟的动作（替换为真实逻辑）
    void actionStart(); // 按下开始
    void actionStop();  // 释放停止

private:
    // 子控件
    QPushButton* m_btnClose = nullptr; // 左侧：双击关闭（也能拖动）
    QLabel* m_mainIcon = nullptr; // 可选主图标（在关闭按钮右侧）
    QPushButton* m_btnAction = nullptr; // 右侧：按住启动服务

    // 服务
	SimpleWavRecorder* m_recorder = nullptr;

    // 拖动状态
    bool m_dragging = false;
    QPoint m_dragOffset;

    // 隐藏/收起状态
    bool m_hidden = false;
    Edge m_hiddenEdge = None;
    QRect m_savedGeometry;
    int m_tabVisible = 8; // 收起后可见像素

    // 按住倒计时
    QTimer m_holdTimer;   // single shot 30s
    QTimer m_holdTick;    // tick 每 100ms 更新显示
    int m_holdElapsedMs = 0;
    bool m_holdExpired = false;

    // 动画
    QPropertyAnimation* m_anim = nullptr;
};