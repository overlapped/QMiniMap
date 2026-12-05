#include <QApplication>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QWidget>
#include <QVBoxLayout>
#include <QWheelEvent>
#include "QMiniMap/QMiniMapView.h"

class WheelZoomFilter : public QObject
{
public:
    explicit WheelZoomFilter(QGraphicsView *view) : QObject(view), m_view(view) {}
protected:
    bool eventFilter(QObject *obj, QEvent *event) override
    {
        if (event->type() == QEvent::Wheel && m_view) {
            QWheelEvent *wheelEvent = static_cast<QWheelEvent *>(event);
            const double angle = wheelEvent->angleDelta().y();
            if (angle != 0) {
                const double factor = (angle > 0) ? 1.15 : (1.0 / 1.15);
                m_view->scale(factor, factor);
                wheelEvent->accept();
                return true;
            }
        }
        return QObject::eventFilter(obj, event);
    }
private:
    QGraphicsView *m_view;
};

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // Сцена БОЛЬШАЯ (1200x900), но объекты тоже большие
    QGraphicsScene *scene = new QGraphicsScene();
    scene->setSceneRect(0, 0, 1200, 900);

    // Крупные объекты
    scene->addRect(100, 100, 400, 300, QPen(Qt::red, 4), QBrush(Qt::yellow));      // большой жёлтый
    scene->addEllipse(700, 500, 300, 300, QPen(Qt::blue, 4), QBrush(Qt::cyan));     // синий круг
    scene->addRect(800, 100, 300, 200, QPen(Qt::darkGreen, 4), QBrush(Qt::green));  // зелёный
    scene->addEllipse(100, 550, 250, 250, QPen(Qt::darkYellow, 4), QBrush(Qt::yellow)); // жёлтый круг

    QWidget window;

    QGraphicsView *mainView = new QGraphicsView(&window);
    mainView->setScene(scene);
    mainView->setRenderHint(QPainter::Antialiasing);
    mainView->setFrameShape(QFrame::NoFrame);
    mainView->viewport()->installEventFilter(new WheelZoomFilter(mainView));

    QVBoxLayout *layout = new QVBoxLayout(&window);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(mainView);

    QMiniMapView *miniMap = new QMiniMapView(mainView);
    miniMap->setSourceView(mainView);
    miniMap->setFixedSize(250, 200);
    miniMap->setLocation(QMiniMapView::Location::TopRight);
    miniMap->setMargin(8);

    miniMap->setStyleSheet(
        "QMiniMapView {"
        "  qproperty-frameColor: red;"
        "  qproperty-frameWidth: 3;"
        "  qproperty-mapBackground: rgba(0,0,0,120);"
        "}"
    );

    window.resize(800, 600);
    window.show();

    // Устанавливаем зум так, чтобы видеть ~60-70% сцены.
    // Тогда рамка на миникарте будет крупной, но не на всю миникарту.
    mainView->resetTransform();
    // Масштаб 0.7 означает: сцена 1200x900 видна как 840x630 — чуть больше окна 800x600.
    mainView->scale(0.7, 0.7);
    mainView->centerOn(scene->sceneRect().center());

    return app.exec();
}