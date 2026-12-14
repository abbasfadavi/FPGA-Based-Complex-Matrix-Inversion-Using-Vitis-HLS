# FPGA-Based Complex Matrix Inversion Using Vitis HLS

## Overview

This project presents an FPGA-based implementation of complex matrix inversion using the **Gauss–Jordan elimination algorithm**.

The design is developed in C/C++ and synthesized using AMD Vitis HLS. The main objective is to reduce computational latency and memory utilization while maintaining a practical FPGA resource footprint.

The implementation supports different matrix dimensions and uses complex single-precision floating-point arithmetic (Complex FP32).

## Key Features

- Complex matrix inversion using the Gauss–Jordan algorithm.
- Single-precision floating-point arithmetic (FP32).
- Parameterized matrix dimensions.
- BRAM-based internal memory architecture.
- Pipelined arithmetic operations.
- Loop unrolling for parallel computation.
- Hardware resource and timing evaluation using Vivado.

## Implementation

The input matrix is augmented with an identity matrix:

\[
[A \mid I]
\]

The Gauss–Jordan algorithm performs pivot normalization and row elimination to transform the left-hand side into an identity matrix. The right-hand side then contains the inverse of the original matrix.

The hardware implementation uses:
- Complex arithmetic units.
- On-chip BRAM storage.
- Pipelining and loop unrolling.
- Configurable matrix dimensions.

The current implementation uses an unroll factor of 3.

## Performance Results

The proposed implementation is evaluated for three matrix dimensions and compared with the reported results of Xilinx XAPP1317.

| Implementation | Size | CP Required (ns) | CP Achieved (ns) | Cycles | Latency |
|---|---:|---:|---:|---:|---:|
| Xilinx XAPP1317 | 16×16 | 4 | 3.194 | 45,861 | 146 µs |
| Xilinx XAPP1317 | 20×20 | 4 | 3.030 | 66,063 | 200 µs |
| Xilinx XAPP1317 | 32×32 | 4 | 2.849 | 203,637 | 581 µs |
| **Proposed Design** | **16×16** | **8** | **7.071** | **9,072** | **64 µs** |
| **Proposed Design** | **20×20** | **8** | **6.895** | **15,172** | **104 µs** |
| **Proposed Design** | **32×32** | **8** | **6.975** | **46,275** | **322 µs** |

## FPGA Resource Utilization

| Implementation | Size | BRAM | DSP | FF | LUT | Unroll |
|---|---:|---:|---:|---:|---:|---:|
| Xilinx XAPP1317 | 16×16 | 22 | 60 | 10k | 9k | — |
| Xilinx XAPP1317 | 20×20 | 22 | 60 | 10k | 10k | — |
| Xilinx XAPP1317 | 32×32 | 44 | 60 | 9k | 8.5k | — |
| **Proposed Design** | **16×16** | **6** | **63** | **10k** | **8k** | **3** |
| **Proposed Design** | **20×20** | **6** | **62** | **10k** | **8k** | **3** |
| **Proposed Design** | **32×32** | **12** | **63** | **12k** | **9k** | **3** |

## Performance Highlights

Compared with the reported Xilinx XAPP1317 results:

- Approximately **80.2% fewer clock cycles** for 16×16 matrices.
- Approximately **77.0% fewer clock cycles** for 20×20 matrices.
- Approximately **77.3% fewer clock cycles** for 32×32 matrices.
- Up to **72.7% reduction in BRAM utilization** across the evaluated matrix sizes.
- Lower absolute execution latency for all three evaluated matrix dimensions.

The proposed architecture achieves these results with a DSP utilization comparable to the reference implementation.

## Tools and Technologies

- C/C++
- AMD Vitis HLS
- AMD Vivado
- FPGA-based hardware synthesis
- Complex single-precision floating-point arithmetic

## Notes

The clock constraints differ between the proposed implementation and Xilinx XAPP1317 (8 ns and 4 ns, respectively). Therefore, the reported latency and resource results should be interpreted alongside their respective timing constraints.

The reported results represent the evaluated configurations and matrix dimensions.

## Conclusion

The proposed FPGA implementation demonstrates that loop-level parallelism, pipelining, and an optimized memory architecture can significantly reduce the execution latency and BRAM requirements of complex matrix inversion.

The results show promising performance across 16×16, 20×20, and 32×32 matrix dimensions.
