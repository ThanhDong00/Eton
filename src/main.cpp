#include <qapplication.h>
#include <qmainwindow.h>

int main(int argc, char *argv[]) {
  // Start Qt Server
  QApplication app(argc, argv);

  // Create Window
  QMainWindow window;
  window.setWindowTitle("Eton");
  window.resize(1000, 700);
  window.show();

  return app.exec();
}
