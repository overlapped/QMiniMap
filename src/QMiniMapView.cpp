#include "QMiniMap/QMiniMapView.h"
#include <QApplication>
#include <QContextMenuEvent>
#include <QCursor>
#include <QGraphicsScene>
#include <QMenu>
#include <QMouseEvent>
#include <QPainter>
#include <QScrollBar>
#include <QTimer>
#include <QWheelEvent>

QMiniMapView::QMiniMapView(QWidget* parent) : QGraphicsView(parent)
{
    setInteractive(false);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setFrameShape(QFrame::NoFrame);
    setBackgroundBrush(m_mapBackground);

    viewport()->setCursor(Qt::PointingHandCursor);
    viewport()->setMouseTracking(true);

    if (parent)
    {
        parent->installEventFilter(this);
        scheduleUpdatePosition();
    }
}

void QMiniMapView::setSourceView(QGraphicsView* view)
{
    if (m_sourceView == view)
        return;

    // Отключаем коннекты от старого source view
    if (m_sourceView)
    {
        disconnect(m_sourceView.data(), nullptr, this, nullptr);
        if (auto* hs = m_sourceView->horizontalScrollBar())
            disconnect(hs, nullptr, this, nullptr);
        if (auto* vs = m_sourceView->verticalScrollBar())
            disconnect(vs, nullptr, this, nullptr);
    }

    m_sourceView = view;

    if (!m_sourceView)
        return;

    setScene(m_sourceView->scene());

    connect(m_sourceView->horizontalScrollBar(), &QScrollBar::valueChanged, this,
            [this] { update(); });
    connect(m_sourceView->verticalScrollBar(), &QScrollBar::valueChanged, this,
            [this] { update(); });
    connect(m_sourceView->horizontalScrollBar(), &QScrollBar::rangeChanged, this,
            [this] { update(); });
    connect(m_sourceView->verticalScrollBar(), &QScrollBar::rangeChanged, this,
            [this] { update(); });

    // Привязываем QPointer к удалению source view
    connect(m_sourceView.data(), &QObject::destroyed, this,
            [this]
            {
                m_sourceView = nullptr;
                update();
            });

    if (scene())
    {
        fitInView(scene()->sceneRect(), Qt::KeepAspectRatio);
    }
}

void QMiniMapView::paintEvent(QPaintEvent* event)
{
    QGraphicsView::paintEvent(event);

    if (!m_sourceView || !scene())
        return;

    QPainter painter(viewport());
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setClipRect(viewport()->rect());

    QRectF viewportSceneRect =
        m_sourceView->mapToScene(m_sourceView->viewport()->rect()).boundingRect();

    QPolygonF viewportPoly = mapFromScene(viewportSceneRect);

    QPen pen(m_frameColor);
    pen.setWidth(m_frameWidth);
    painter.setPen(pen);
    painter.setBrush(m_frameFillColor);
    painter.drawPolygon(viewportPoly);
}

void QMiniMapView::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton && m_sourceView && scene())
    {
        const auto edge = hitTest(event->pos());
        if (edge != ResizeEdge::None)
        {
            startResize(edge, event->pos());
        }
        else
        {
            centerSourceViewAt(event->pos());
        }
        event->accept();
        return;
    }
    QGraphicsView::mousePressEvent(event);
}

void QMiniMapView::mouseMoveEvent(QMouseEvent* event)
{
    if (m_activeEdge != ResizeEdge::None)
    {
        performResize(event->pos());
        event->accept();
        return;
    }

    const auto edge = hitTest(event->pos());
    if (edge != m_hoverEdge)
    {
        m_hoverEdge = edge;
        updateCursor(edge);
    }
    QGraphicsView::mouseMoveEvent(event);
}

void QMiniMapView::mouseReleaseEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton && m_activeEdge != ResizeEdge::None)
    {
        endResize();
        m_hoverEdge = hitTest(event->pos());
        updateCursor(m_hoverEdge);
        event->accept();
        return;
    }
    QGraphicsView::mouseReleaseEvent(event);
}

void QMiniMapView::centerSourceViewAt(const QPoint& miniMapPos)
{
    const QPointF scenePos = mapToScene(miniMapPos);
    m_sourceView->centerOn(scenePos);
}

QMiniMapView::ResizeEdge QMiniMapView::hitTest(const QPoint& pos) const
{
    if (!m_sourceView || !scene())
        return ResizeEdge::None;

    const QRectF viewRect =
        m_sourceView->mapToScene(m_sourceView->viewport()->rect()).boundingRect();
    const QPolygonF poly = mapFromScene(viewRect);
    const QRectF rect = poly.boundingRect();

    const int tol = m_hitTestTolerance; // Допуск в пикселях

    const bool nearLeft = qAbs(pos.x() - rect.left()) <= tol;
    const bool nearRight = qAbs(pos.x() - rect.right()) <= tol;
    const bool nearTop = qAbs(pos.y() - rect.top()) <= tol;
    const bool nearBottom = qAbs(pos.y() - rect.bottom()) <= tol;

    const bool insideX = pos.x() >= rect.left() - tol && pos.x() <= rect.right() + tol;
    const bool insideY = pos.y() >= rect.top() - tol && pos.y() <= rect.bottom() + tol;

    if (nearLeft && nearTop)
        return ResizeEdge::TopLeft;
    if (nearRight && nearTop)
        return ResizeEdge::TopRight;
    if (nearLeft && nearBottom)
        return ResizeEdge::BottomLeft;
    if (nearRight && nearBottom)
        return ResizeEdge::BottomRight;
    if (nearLeft && insideY)
        return ResizeEdge::Left;
    if (nearRight && insideY)
        return ResizeEdge::Right;
    if (nearTop && insideX)
        return ResizeEdge::Top;
    if (nearBottom && insideX)
        return ResizeEdge::Bottom;

    if (rect.contains(pos))
        return ResizeEdge::Move;

    return ResizeEdge::None;
}

void QMiniMapView::updateCursor(ResizeEdge edge)
{
    switch (edge)
    {
    case ResizeEdge::Left:
    case ResizeEdge::Right:
        viewport()->setCursor(Qt::SizeHorCursor);
        break;
    case ResizeEdge::Top:
    case ResizeEdge::Bottom:
        viewport()->setCursor(Qt::SizeVerCursor);
        break;
    case ResizeEdge::TopLeft:
    case ResizeEdge::BottomRight:
        viewport()->setCursor(Qt::SizeFDiagCursor);
        break;
    case ResizeEdge::TopRight:
    case ResizeEdge::BottomLeft:
        viewport()->setCursor(Qt::SizeBDiagCursor);
        break;
    case ResizeEdge::Move:
        viewport()->setCursor(Qt::SizeAllCursor);
        break;
    case ResizeEdge::None:
        viewport()->setCursor(Qt::PointingHandCursor);
        break;
    }
}

void QMiniMapView::startResize(ResizeEdge edge, const QPoint& pos)
{
    if (!m_sourceView || !scene())
        return;
    m_activeEdge = edge;
    m_startPos = pos;
    m_startSceneRect = m_sourceView->mapToScene(m_sourceView->viewport()->rect()).boundingRect();
}

void QMiniMapView::performResize(const QPoint& pos)
{
    if (!m_sourceView || !scene())
        return;

    if (m_activeEdge == ResizeEdge::Move)
    {
        centerSourceViewAt(pos);
        return;
    }

    const QPointF scenePos = mapToScene(pos);
    const QPointF sceneStart = mapToScene(m_startPos);
    QRectF newRect = m_startSceneRect;
    const QPointF delta = scenePos - sceneStart;

    switch (m_activeEdge)
    {
    case ResizeEdge::Left:
        newRect.setLeft(newRect.left() + delta.x());
        break;
    case ResizeEdge::Right:
        newRect.setRight(newRect.right() + delta.x());
        break;
    case ResizeEdge::Top:
        newRect.setTop(newRect.top() + delta.y());
        break;
    case ResizeEdge::Bottom:
        newRect.setBottom(newRect.bottom() + delta.y());
        break;
    case ResizeEdge::TopLeft:
        newRect.setTopLeft(newRect.topLeft() + delta);
        break;
    case ResizeEdge::TopRight:
        newRect.setTopRight(newRect.topRight() + delta);
        break;
    case ResizeEdge::BottomLeft:
        newRect.setBottomLeft(newRect.bottomLeft() + delta);
        break;
    case ResizeEdge::BottomRight:
        newRect.setBottomRight(newRect.bottomRight() + delta);
        break;
    default:
        return;
    }

    if (newRect.width() < 5 || newRect.height() < 5)
        return;

    QPointF anchor;
    switch (m_activeEdge)
    {
    case ResizeEdge::Left:
    case ResizeEdge::TopLeft:
    case ResizeEdge::BottomLeft:
        anchor = newRect.topRight();
        break;
    case ResizeEdge::Right:
    case ResizeEdge::TopRight:
    case ResizeEdge::BottomRight:
        anchor = newRect.topLeft();
        break;
    case ResizeEdge::Top:
        anchor = newRect.bottomLeft();
        break;
    case ResizeEdge::Bottom:
        anchor = newRect.topLeft();
        break;
    default:
        return;
    }

    m_sourceView->fitInView(newRect, Qt::KeepAspectRatio);

    const QRectF actual = m_sourceView->mapToScene(m_sourceView->viewport()->rect()).boundingRect();
    QPointF actualAnchor;
    switch (m_activeEdge)
    {
    case ResizeEdge::Left:
    case ResizeEdge::TopLeft:
    case ResizeEdge::BottomLeft:
        actualAnchor = actual.topRight();
        break;
    case ResizeEdge::Right:
    case ResizeEdge::TopRight:
    case ResizeEdge::BottomRight:
        actualAnchor = actual.topLeft();
        break;
    case ResizeEdge::Top:
        actualAnchor = actual.bottomLeft();
        break;
    case ResizeEdge::Bottom:
        actualAnchor = actual.topLeft();
        break;
    default:
        return;
    }

    m_sourceView->centerOn(m_sourceView->mapToScene(m_sourceView->viewport()->rect().center()) +
                           (anchor - actualAnchor));
}

void QMiniMapView::endResize()
{
    m_activeEdge = ResizeEdge::None;
}

void QMiniMapView::setLocation(Location loc)
{
    m_location = loc;
    scheduleUpdatePosition();
}

void QMiniMapView::setMargin(int margin)
{
    m_margin = margin;
    scheduleUpdatePosition();
}

void QMiniMapView::scheduleUpdatePosition()
{
    QTimer::singleShot(0, this, [this] { updatePosition(); });
}

bool QMiniMapView::eventFilter(QObject* watched, QEvent* event)
{
    if (watched == parentWidget())
    {
        switch (event->type())
        {
        case QEvent::Resize:
        case QEvent::Show:
        case QEvent::LayoutRequest:
        case QEvent::Move:
            scheduleUpdatePosition();
            break;
        default:
            break;
        }
    }
    return QGraphicsView::eventFilter(watched, event);
}

void QMiniMapView::updatePosition()
{
    QWidget* p = parentWidget();
    if (!p)
        return;

    QWidget* area = p;
    if (auto* gv = qobject_cast<QGraphicsView*>(p))
    {
        area = gv->viewport();
    }

    const QRect pr = area->rect();
    const QSize s = size();

    int x = 0, y = 0;
    switch (m_location)
    {
    case Location::TopLeft:
        x = m_margin;
        y = m_margin;
        break;
    case Location::TopRight:
        x = pr.width() - s.width() - m_margin;
        y = m_margin;
        break;
    case Location::BottomLeft:
        x = m_margin;
        y = pr.height() - s.height() - m_margin;
        break;
    case Location::BottomRight:
        x = pr.width() - s.width() - m_margin;
        y = pr.height() - s.height() - m_margin;
        break;
    }

    if (area != p)
    {
        const QPoint offset = area->mapTo(p, QPoint(0, 0));
        x += offset.x();
        y += offset.y();
    }

    move(x, y);
    raise();
}

void QMiniMapView::setFrameColor(const QColor& c)
{
    if (m_frameColor == c)
        return;
    m_frameColor = c;
    update();
}

void QMiniMapView::setFrameFillColor(const QColor& c)
{
    if (m_frameFillColor == c)
        return;
    m_frameFillColor = c;
    update();
}

void QMiniMapView::setFrameWidth(int w)
{
    if (m_frameWidth == w)
        return;
    m_frameWidth = w;
    update();
}

void QMiniMapView::setMapBackground(const QColor& c)
{
    if (m_mapBackground == c)
        return;
    m_mapBackground = c;
    setBackgroundBrush(m_mapBackground);
    update();
}

void QMiniMapView::setHitTestTolerance(int tol)
{
    if (tol < 1)
        return;
    if (m_hitTestTolerance == tol)
        return;
    m_hitTestTolerance = tol;
    update();
}

void QMiniMapView::contextMenuEvent(QContextMenuEvent* event)
{
    if (!m_sourceView || !scene())
    {
        QGraphicsView::contextMenuEvent(event);
        return;
    }

    QMenu menu(this);
    menu.addAction(tr("Zoom 50%"), this, [this] { applyZoomPercent(50); });
    menu.addAction(tr("Zoom 100%"), this, [this] { applyZoomPercent(100); });
    menu.addAction(tr("Zoom 200%"), this, [this] { applyZoomPercent(200); });
    menu.addAction(tr("Zoom 400%"), this, [this] { applyZoomPercent(400); });
    menu.addAction(tr("Zoom 800%"), this, [this] { applyZoomPercent(800); });
    menu.addSeparator();
    menu.addAction(tr("Fit to view"), this, [this] { fitSourceView(); });
    menu.addAction(tr("Center"), this, [this] { centerSourceView(); });
    menu.addAction(tr("Reset"), this, [this] { resetSourceView(); });

    menu.exec(event->globalPos());
    event->accept();
}

void QMiniMapView::applyZoomPercent(int percent)
{
    if (!m_sourceView || !scene())
        return;

    // Запоминаем текущий центр в координатах сцены до смены зума.
    // Это позволяет зуму не "прыгать" к центру сцены, если пользователь
    /// смотрит на другой фрагмент.
    const QPointF currentCenter =
        m_sourceView->mapToScene(m_sourceView->viewport()->rect().center());

    m_sourceView->resetTransform();
    m_sourceView->fitInView(scene()->sceneRect(), Qt::KeepAspectRatio);

    const qreal baseScale = m_sourceView->transform().m11();
    const qreal targetScale = baseScale * (percent / 100.0);
    m_sourceView->resetTransform();
    m_sourceView->scale(targetScale, targetScale);
    m_sourceView->centerOn(currentCenter);
}

void QMiniMapView::fitSourceView()
{
    if (!m_sourceView || !scene())
        return;
    m_sourceView->fitInView(scene()->sceneRect(), Qt::KeepAspectRatio);
}

void QMiniMapView::centerSourceView()
{
    if (!m_sourceView || !scene())
        return;
    m_sourceView->centerOn(scene()->sceneRect().center());
}

void QMiniMapView::resetSourceView()
{
    if (!m_sourceView || !scene())
        return;
    m_sourceView->resetTransform();
    m_sourceView->fitInView(scene()->sceneRect(), Qt::KeepAspectRatio);
}

void QMiniMapView::wheelEvent(QWheelEvent* event)
{
    if (m_sourceView && scene())
    {
        const QPointF scenePos = mapToScene(event->position().toPoint());
        const qreal angle = event->angleDelta().y();
        if (angle != 0)
        {
            const double factor = (angle > 0) ? 1.15 : (1.0 / 1.15);
            m_sourceView->scale(factor, factor);
            m_sourceView->centerOn(scenePos);
            event->accept();
            return;
        }
    }
    QGraphicsView::wheelEvent(event);
}
