#pragma once

#include <QColor>
#include <QGraphicsView>
#include <QPointF>
#include <QPointer>

class QMiniMapView : public QGraphicsView
{
    Q_OBJECT

    Q_PROPERTY(QColor frameColor READ frameColor WRITE setFrameColor)
    Q_PROPERTY(QColor frameFillColor READ frameFillColor WRITE setFrameFillColor)
    Q_PROPERTY(int frameWidth READ frameWidth WRITE setFrameWidth)
    Q_PROPERTY(QColor mapBackground READ mapBackground WRITE setMapBackground)
    Q_PROPERTY(int hitTestTolerance READ hitTestTolerance WRITE setHitTestTolerance)

  public:
    enum class Location
    {
        TopLeft,
        TopRight,
        BottomLeft,
        BottomRight
    };
    Q_ENUM(Location)

    explicit QMiniMapView(QWidget* parent = nullptr);

    void setSourceView(QGraphicsView* view);
    QGraphicsView* sourceView() const { return m_sourceView; }

    void setLocation(Location loc);
    Location location() const { return m_location; }

    void setMargin(int margin);
    int margin() const { return m_margin; }

    // Свойства стиля
    QColor frameColor() const { return m_frameColor; }
    void setFrameColor(const QColor& c);

    QColor frameFillColor() const { return m_frameFillColor; }
    void setFrameFillColor(const QColor& c);

    int frameWidth() const { return m_frameWidth; }
    void setFrameWidth(int w);

    QColor mapBackground() const { return m_mapBackground; }
    void setMapBackground(const QColor& c);

    int hitTestTolerance() const { return m_hitTestTolerance; }
    void setHitTestTolerance(int tol);

  protected:
    void wheelEvent(QWheelEvent *event) override;
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void contextMenuEvent(QContextMenuEvent* event) override;
    bool eventFilter(QObject* watched, QEvent* event) override;

  private:
    enum class ResizeEdge
    {
        None,
        Left,
        Right,
        Top,
        Bottom,
        TopLeft,
        TopRight,
        BottomLeft,
        BottomRight,
        Move
    };

    void centerSourceViewAt(const QPoint& miniMapPos);
    void updatePosition();
    void scheduleUpdatePosition();

    void applyZoomPercent(int percent);
    void fitSourceView();
    void centerSourceView();
    void resetSourceView();

    ResizeEdge hitTest(const QPoint& pos) const;
    void updateCursor(ResizeEdge edge);
    void startResize(ResizeEdge edge, const QPoint& pos);
    void performResize(const QPoint& pos);
    void endResize();

    QPointer<QGraphicsView> m_sourceView = nullptr;
    Location m_location = Location::TopRight;
    int m_margin = 8;
    int m_hitTestTolerance = 6;

    QColor m_frameColor{255, 255, 255, 200};
    QColor m_frameFillColor{255, 255, 255, 30};
    int m_frameWidth = 2;
    QColor m_mapBackground{30, 30, 30, 180};

    ResizeEdge m_activeEdge = ResizeEdge::None;
    ResizeEdge m_hoverEdge = ResizeEdge::None;
    QRectF m_startSceneRect;
    QPoint m_startPos;
};
