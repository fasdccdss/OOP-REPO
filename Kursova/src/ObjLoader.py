from vpython import *
from PySide6.QtWidgets import *

def LoadOBJ():
    obj_path = GetOBJpath()
    convertOBJ(obj_path)

def convertOBJ(obj_path: str):
     

def GetOBJpath():
    file_path, _ = QFileDialog.getOpenFileName(
        None,
        "Select an OBJ file",
        "",
        "OBJ Files (*.obj)"
    )

    if not file_path:
        return None  # User cancelled

    return file_path