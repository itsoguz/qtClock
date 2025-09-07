#include <QApplication>
#include <QMainWindow>
#include <QLabel>
#include <QVBoxLayout>
#include <QTimer>
#include <QTime>
#include <QPainter>
#include <QWidget>

// Global declarations
QMainWindow* mainWindow;
QLabel* digitalClock;
QWidget* analogClock;
QTimer* clockTimer;

// Forward declarations
void updateClock();
void paintAnalogClock(QWidget* widget);

// Custom QWidget that uses function pointer style paint event
class AnalogClockWidget : public QWidget {
public:
    AnalogClockWidget(QWidget* parent = nullptr) : QWidget(parent) {
        setMinimumSize(200, 200);
    }

protected:
    void paintEvent(QPaintEvent*) override {
        paintAnalogClock(this);
    }
};

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    // Main Window
    mainWindow = new QMainWindow;
    mainWindow->setWindowTitle("qtClock: Clock App");
    mainWindow->resize(400, 300);

    QWidget* centralWidget = new QWidget;
    mainWindow->setCentralWidget(centralWidget);
    QVBoxLayout* layout = new QVBoxLayout(centralWidget);

    // Analog Clock (custom painting)
    analogClock = new AnalogClockWidget;
    layout->addWidget(analogClock, 0, Qt::AlignCenter);

    // Digital Clock
    digitalClock = new QLabel;
    digitalClock->setAlignment(Qt::AlignCenter);
    digitalClock->setStyleSheet("font-size: 36px; font-weight: bold;");
    layout->addWidget(digitalClock);

    // Clock update timer
    clockTimer = new QTimer;
    QObject::connect(clockTimer, &QTimer::timeout, updateClock);
    clockTimer->start(1000);  // every second
    updateClock();

    mainWindow->show();
    return app.exec();
}

// Update both digital and analog clocks
void updateClock() {
    QTime currentTime = QTime::currentTime();
    digitalClock->setText(currentTime.toString("hh:mm:ss"));
    analogClock->update();  // trigger repaint
}

// Draw analog clock
void paintAnalogClock(QWidget* widget) {
    QPainter painter(widget);
    painter.setRenderHint(QPainter::Antialiasing);

    int side = qMin(widget->width(), widget->height());
    painter.translate(widget->width() / 2, widget->height() / 2);
    painter.scale(side / 200.0, side / 200.0);

    // Clock background
    painter.setPen(Qt::NoPen);
    painter.setBrush(Qt::white);
    painter.drawEllipse(QPoint(0, 0), 95, 95);

    painter.setPen(Qt::black);
    for (int i = 0; i < 12; ++i) {
        painter.drawLine(88, 0, 96, 0);
        painter.rotate(30.0);
    }

    QTime time = QTime::currentTime();

    // Hour hand
    painter.save();
    painter.rotate(30.0 * (time.hour() + time.minute() / 60.0));
    painter.setPen(QPen(Qt::black, 5));
    painter.drawLine(0, 0, 0, -50);
    painter.restore();

    // Minute hand
    painter.save();
    painter.rotate(6.0 * (time.minute() + time.second() / 60.0));
    painter.setPen(QPen(Qt::black, 3));
    painter.drawLine(0, 0, 0, -70);
    painter.restore();

    // Second hand
    painter.save();
    painter.rotate(6.0 * time.second());
    painter.setPen(QPen(Qt::red, 1));
    painter.drawLine(0, 0, 0, -80);
    painter.restore();

    // Center dot
    painter.setPen(Qt::NoPen);
    painter.setBrush(Qt::black);
    painter.drawEllipse(QPoint(0, 0), 5, 5);
}

