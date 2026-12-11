# import Buttons
import time
from vpython import *
from RenderWindow import *
from Buttons import createAllButtons

vPythonCanvas: canvas = None

def buildRenderer():
    vPythonCanvas = canvas(width=600, height=300, background=color.black)
    sphere(radius=1, color=color.green)

    while True:
        time.sleep(1)

if __name__ == "__main__":
    # створення qt вікна, яке містить наш рендер
    windowClass = RenderWindowClass(_canvas = vPythonCanvas)
    window, app = windowClass.initWindow(startVPythonFunc = buildRenderer)
    # додавання кнопок
    createAllButtons(window)

    windowClass.startApp(app)

# оновлення розміру вікна рендеру в залежності від розміру батківського вікна