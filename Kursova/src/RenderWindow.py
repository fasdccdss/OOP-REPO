import sys
import os
import time
from multiprocessing import Process
from urllib.request import urlopen
from vpython import canvas

# configure vpython before importing it
os.environ["VPYTHON_HTTP_PORT"] = "8765"
os.environ["VPYTHON_NO_LAUNCH_BROWSER"] = "1"

# wait until VPython's local HTTP server is available
def wait_for_vpython_server(process):
    deadline = time.monotonic() + 30

    while time.monotonic() < deadline:
        if not process.is_alive():
            raise RuntimeError("VPython server process exited during startup.")

        try:
            with urlopen("http://127.0.0.1:8765/", timeout=1) as response:
                response.read()

            # Give the WebSocket server time to finish starting
            time.sleep(0.2)
            return

        except OSError:
            time.sleep(0.1)

    raise TimeoutError("VPython server did not start on port 8765.")

from PySide6.QtWidgets import QApplication, QMainWindow
from PySide6.QtWebEngineWidgets import QWebEngineView
from PySide6.QtCore import *

class RenderWindowClass(QMainWindow):
    # процес рендеру
    vPythonProcess = None
    # полотно рендеру
    vPythonCanvas: canvas
    # qt app
    app: QApplication
    # функція зміни розміру полотна рендера, яка буде встановлена при ініціалізації класу
    # resizeFunction: function

    def __init__(self, _canvas: canvas):
        # створення q application
        self.app = QApplication(sys.argv)
        # вбудований ініт
        super().__init__()

        self.setWindowTitle("3D Renderer")

        self.view = QWebEngineView()
        self.setCentralWidget(self.view)

        self.vPythonCanvas = _canvas
        # self.resizeFunction = _resizeFunction

    def resizeEvent(self, event):
        super().resizeEvent(event)

        # self.resizeCanvas(self.resizeFunction)
        
        width = event.size().width()
        height = event.size().height()

        self.resizeCanvasWithWindow(width, height, 100, 100)

    def resizeCanvasWithWindow(self, windowHeight: float, windowWidth: float,
                            canvasHeightPercent: int, canvasWidthPercent: int):
        if canvasHeightPercent > 100:
            canvasHeightPercent = 100
            raise ValueError("Процентне відношення висоти полотна повинно бути менше за 100")
        if canvasWidthPercent > 100:
            canvasWidthPercent = 100
            raise ValueError("Процентне відношення ширини полотна повинно бути менше за 100")

        if canvasHeightPercent < 1:
            canvasHeightPercent = 1
            raise ValueError("Процентне відношення висоти полотна повинно бути більше за 1")
        if canvasWidthPercent < 1:
            canvasHeightPercent = 1
            raise ValueError("Процентне відношення ширини полотна повинно бути більше за 1")
        
        canvasHeightMultiplier = canvasHeightPercent * 0.01
        canvasWidthMultiplier = canvasWidthPercent * 0.01

        newCanvasHeight = windowHeight * canvasHeightMultiplier
        newCanvasWidth = windowWidth * canvasWidthMultiplier

        canvas.height = newCanvasHeight
        canvas.width = newCanvasWidth
    
    def resizeCanvas(resizeFunction):
        resizeFunction()

    def initWindow(self, startVPythonFunc):
        # Create the Qt application
        # app = QApplication(sys.argv)

        # Start VPython separately
        self.VPythonProcess = Process(target=startVPythonFunc, daemon=True)
        self.VPythonProcess.start()

        try:
            # Wait until VPython's HTTP server is ready
            wait_for_vpython_server(self.VPythonProcess)

            # встановлення посилання на локальну сторінку браузеру у якому буде йти відображення
            self.view.setUrl(QUrl("http://127.0.0.1:8765"))

            self.resize(1000, 700)
            self.show()

            # Load VPython's local renderer inside Qt
            # window.view.setUrl(QUrl("http://127.0.0.1:8765"))

            return self;
        except Exception:
            self.stopVPython()
            raise

    def startApp(self):
        try:
            sys.exit(self.app.exec())
        finally:
            self.stopVPython()


    def stopVPython(self):
        # Stop the VPython process when the Qt application exits
        if self.VPythonProcess.is_alive() and self.VPythonProcess != None:
            self.VPythonProcess.terminate()
            self.VPythonProcess.join(timeout=3)