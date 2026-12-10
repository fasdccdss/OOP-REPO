# import Buttons
import time
from vpython import *
from RenderWindow import *

def buildRenderer():
    sphere = sphere(radius=1, color=color.green)
    import Buttons

    while True:
        time.sleep(1)

# створення вікна, яке містить наш рендер
window = RenderWindowClass()
window.createWindow(startVPythonFunc = buildRenderer)