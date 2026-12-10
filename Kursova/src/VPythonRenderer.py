from abc import *
import time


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
