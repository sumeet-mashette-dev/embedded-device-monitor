
from conan import ConanFile
from conan.tools.cmake import CMakeDeps, CMakeToolchain, cmake_layout


class EmbeddedDeviceMonitorConan(ConanFile):
    name = "embedded-device-monitor"
    version = "0.1"
    package_type = "application"

    settings = "os", "arch", "compiler", "build_type"

    requires = "gtest/1.14.0"

    def layout(self):
        cmake_layout(self)

    def generate(self):
        toolchain = CMakeToolchain(self)
        toolchain.generate()

        deps = CMakeDeps(self)
        deps.generate()
