#include <QtTest>
#include <QApplication>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QWidget>

#include "QMiniMap/QMiniMapView.h"

class tst_QMiniMapView : public QObject
{
    Q_OBJECT

private slots:
    void testSetSourceViewTwice()
    {
        QGraphicsView view;
        QMiniMapView miniMap;

        // Первый вызов
        miniMap.setSourceView(&view);

        // Второй вызов с тем же указателем — не должен вызывать crash
        miniMap.setSourceView(&view);

        // sourceView должен остаться тем же
        QCOMPARE(miniMap.sourceView(), &view);
    }

    void testLocation()
    {
        QMiniMapView miniMap;

        // Test all four locations
        miniMap.setLocation(QMiniMapView::Location::TopLeft);
        QCOMPARE(miniMap.location(), QMiniMapView::Location::TopLeft);

        miniMap.setLocation(QMiniMapView::Location::TopRight);
        QCOMPARE(miniMap.location(), QMiniMapView::Location::TopRight);

        miniMap.setLocation(QMiniMapView::Location::BottomLeft);
        QCOMPARE(miniMap.location(), QMiniMapView::Location::BottomLeft);

        miniMap.setLocation(QMiniMapView::Location::BottomRight);
        QCOMPARE(miniMap.location(), QMiniMapView::Location::BottomRight);
    }

    void testHitTestToleranceProperty()
    {
        QMiniMapView miniMap;

        // По умолчанию 6
        QCOMPARE(miniMap.hitTestTolerance(), 6);

        // Устанавливаем 15
        miniMap.setHitTestTolerance(15);
        QCOMPARE(miniMap.hitTestTolerance(), 15);

        // Минимальное значение 1
        miniMap.setHitTestTolerance(1);
        QCOMPARE(miniMap.hitTestTolerance(), 1);

        // Попытка установить 0 — должно игнорироваться
        miniMap.setHitTestTolerance(0);
        // После установки 0 значение должно остаться 1
        QCOMPARE(miniMap.hitTestTolerance(), 1);
    }

    void testSourceViewDeleted()
    {
        auto *view = new QGraphicsView();
        QMiniMapView miniMap;
        miniMap.setSourceView(view);

        QCOMPARE(miniMap.sourceView(), view);

        delete view;

        // QPointer должен обнулиться
        QCOMPARE(miniMap.sourceView(), nullptr);

        // update() не должен падать
        miniMap.update();
    }
};

QTEST_MAIN(tst_QMiniMapView)

#include "tst_qminimap.moc"
