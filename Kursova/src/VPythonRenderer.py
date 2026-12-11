from abc import *
import time
import vpython
from PySide6.QtWidgets import QMainWindow


class VPythonRenderer(ABC):
    @abstractmethod
    def create_scene(self, vp):
        pass

    def start_vpython(self):
        import vpython

        # Create the scene defined by the subclass
        self.create_scene(vpython)

        # Keep the VPython process alive
        while True:
            time.sleep(1)

def resizeCanvasWithWindow(canvas : vpython.canvas, window: QMainWindow,
                            canvasHeightPercent: int, canvasWidthPercent: int):
    canvasHeightMultiplier = canvasHeightPercent * 0.01
    canvasWidthMultiplier = canvasWidthPercent * 0.01

    # newCanvasHeight = window.height * canvasHeightMultiplier
    # newCanvasWidth = window.width * canvasWidthMultiplier

    canvas.height = newCanvasHeight
    canvas.width = newCanvasWidth