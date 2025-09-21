#include <pybind11/pybind11.h>
namespace py = pybind11;
PYBIND11_MODULE(hello, m) {
    m.doc() = "minimal hello module";
    m.def("ping", [](){ return "pong"; });
}