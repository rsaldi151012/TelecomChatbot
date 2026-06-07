from conan import ConanFile
from conan.tools.cmake import CMakeToolchain, CMakeDeps, cmake_layout


class TelecomChatbotConan(ConanFile):
    name = "telecom-chatbot-backend"
    version = "0.1.0"
    settings = "os", "compiler", "build_type", "arch"
    generators = "CMakeToolchain", "CMakeDeps"

    def requirements(self):
        self.requires("crow/1.2.0")
        self.requires("libpqxx/7.9.0")
        self.requires("libcurl/8.6.0")
        self.requires("nlohmann_json/3.11.3")
        self.requires("jwt-cpp/0.7.0")
        self.requires("spdlog/1.13.0")
        self.requires("fmt/10.2.1")
        self.requires("openssl/3.2.1")
        self.requires("boost/1.84.0", options={"header_only": True})

    def build_requirements(self):
        self.tool_requires("ninja/1.11.1")

    def layout(self):
        cmake_layout(self)

    def generate(self):
        tc = CMakeToolchain(self)
        tc.variables["CMAKE_CXX_STANDARD"] = "23"
        tc.variables["CMAKE_CXX_STANDARD_REQUIRED"] = "ON"
        tc.variables["CMAKE_CXX_EXTENSIONS"] = "OFF"
        tc.generate()

        deps = CMakeDeps(self)
        deps.generate()

