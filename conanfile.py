from conan import ConanFile
from conan.tools.cmake import cmake_layout


class TraderRecipe(ConanFile):
    settings = "os", "compiler", "build_type", "arch"
    generators = "CMakeDeps", "CMakeToolchain"

    def requirements(self):
        self.requires("glfw/3.4")
        self.requires("imgui/1.92.8")
        self.requires("spdlog/1.17.0")
        self.requires("catch2/[>=3.8 <4]")
        self.requires("sqlite3/3.47.2")
        self.requires("yaml-cpp/0.8.0")
        self.requires("nlohmann_json/3.11.3")

    def layout(self):
        cmake_layout(self, build_folder="")
