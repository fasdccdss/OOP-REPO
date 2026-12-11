import sys
import os
import time
from multiprocessing import Process
from urllib.request import urlopen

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

class RenderWindowClass():
    VPythonProcess = None

    def initWindow(self, startVPythonFunc):
        # Create the Qt application
        app = QApplication(sys.argv)

        # Start VPython separately
        VPythonProcess = Process(target=startVPythonFunc, daemon=True)
        VPythonProcess.start()

        try:
            # Wait until VPython's HTTP server is ready
            wait_for_vpython_server(VPythonProcess)

            # Create the window containing the vpython 3D renderer
            window = QMainWindow()
            window.setWindowTitle("3D Renderer")

            view = QWebEngineView()
            window.setCentralWidget(view)

            window.resize(1000, 700)
            window.show()

            # Load VPython's local renderer inside Qt
            view.setUrl(QUrl("http://127.0.0.1:8765"))

            return window, app;
        except Exception:
            self.stopVPython()
            raise

    def startApp(self, app):
        try:
            sys.exit(app.exec())
        finally:
            self.stopVPython()


    def stopVPython(self):
        # Stop the VPython process when the Qt application exits
        if VPythonProcess.is_alive() and VPythonProcess != None:
            VPythonProcess.terminate()
            VPythonProcess.join(timeout=3)