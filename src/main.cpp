#include "mainwindow.h"
#include <qapplication.h>

int main(int argc, char *argv[]) {
  // Start Qt Server
  QApplication app(argc, argv);

  // Create Window
  MainWindow window;
  window.show();

  return app.exec();
}
