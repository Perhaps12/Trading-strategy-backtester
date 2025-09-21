// engine_bindings.cpp
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <vector>

using std::vector;
namespace py = pybind11;

// IMPORTANT: match your exact signatures (they take vectors BY VALUE)
double SMA(vector<double> data, int k, int o);                 // :contentReference[oaicite:0]{index=0}
double sharpe(vector<double> data, double Rf);                 // :contentReference[oaicite:1]{index=1}
double VaR(vector<double> data, double time, int confidence);  // :contentReference[oaicite:2]{index=2}
double historical_VaR(vector<double> data, int confidence);    // :contentReference[oaicite:3]{index=3}
vector<double> adjustments(vector<double>& portfolio, vector<vector<double>> past_prices, int o);

PYBIND11_MODULE(myengine, m) {
    m.doc() = "Python bindings for the C++ engine (minimal)";
    m.def("sma", &SMA, py::arg("series"), py::arg("k"), py::arg("o")=0);
    m.def("sharpe", &sharpe, py::arg("returns"), py::arg("rf")=0.0);
    m.def("var_gaussian", &VaR, py::arg("returns"), py::arg("time")=1.0, py::arg("confidence")=95);
    m.def("var_hist", &historical_VaR, py::arg("returns"), py::arg("confidence")=95);
    m.def("adjust",
          [](vector<double> portfolio,
             const vector<vector<double>>& past_prices,
             int o) {
              vector<double> tmp = portfolio;          // make a mutable lvalue
              return adjustments(tmp, past_prices, o); // engine copies past_prices anyway
          },
          py::arg("portfolio"), py::arg("past_prices"), py::arg("o")=0,
          "Rebalance one step. portfolio=[qtyA,qtyN,qtyT,cash], past_prices=[3][T] stock-major.");
}