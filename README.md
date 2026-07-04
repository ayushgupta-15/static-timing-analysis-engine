<div align="center">
  <h1>Static Timing Analysis Engine</h1>
  <p>A high-performance C++ engine for gate-level Static Timing Analysis.</p>
</div>

## Why This Project?
This engine implements the core algorithms that power industrial STA tools (like PrimeTime or OpenSTA) — including topological sort, reconvergent fanout handling, and arrival/required time propagation — while aggressively scoping out format-parsing complexities to focus purely on the timing graph mechanics.

## Architecture
Built with the same extensible design patterns as the Circuit Simulation Framework.

1. **Parsers**: Parses a custom gate-level netlist and a simplified JSON technology library.
2. **Timing Graph**: Converts gates and nets into a pin-level DAG representing timing arcs.
3. **Analysis Engine**:
   - `TimingAnalysis` (Base Class)
   - `SetupAnalysis` (Late-mode propagation)
4. **Reporting**: Generates PrimeTime-style timing reports and CSVs.

## Timing Graph & Algorithms
- **Forward Propagation (Arrival Time):** Uses `max` across all converging paths to properly handle reconvergent fanout.
- **Backward Propagation (Required Time):** Uses `min` across diverging paths based on the requested clock period.
- **Critical Path Extraction:** Traces the path of minimum slack through the graph.

## Validation
Validated via rigorous unit tests (GoogleTest) and hand-calculated test circuits including:
- Simple combinational chains
- Reconvergent fanout paths
- Register-to-register paths

## Example Timing Report
```text
====================================
Timing Report
====================================

Clock Period          : 2.000 ns
Worst Slack           : -0.132 ns
Critical Path Delay   : 2.132 ns

------------------------------------
Critical Path
------------------------------------
FF0/Q
  |
  V
INV1
  |
  V
NAND2
  |
  V
FF5/D
```

## Repository Structure
```
sta-engine/
├── src/
│   ├── core/       # Node, Edge, TimingGraph, Gate
│   ├── parser/     # Netlist and TechLib Parsers
│   ├── analysis/   # SetupAnalysis, TopoSort
│   └── output/     # ReportWriter
├── tests/          # GoogleTest suite
├── testcases/      # Sample netlists and techlibs
└── scripts/        # Python visualization scripts
```

## Future Work / Out of Scope
The following are explicitly omitted to maintain focus on core algorithmic complexity:
- Liberty (`.lib`) and SDC parsing
- Verilog netlist parsing
- Multi-corner / Multi-mode analysis
- On-Chip Variation (OCV)
- Crosstalk and Noise analysis
- Clock Tree Synthesis (CTS)
