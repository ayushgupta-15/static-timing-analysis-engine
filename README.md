<div align="center">

<img src="docs/banner.svg" width="900" alt="Static Timing Analysis Engine Banner">

# Static Timing Analysis Engine

**Graph Algorithms • Static Timing Analysis • Critical Path Extraction • Modern C++**

</div>

---

## Why This Project?

Static Timing Analysis (STA) is a fundamental stage of the digital IC implementation flow. Rather than simulating logic values, STA determines whether every timing path satisfies a given clock period by propagating delays through a timing graph. This project focuses on implementing the core graph algorithms behind industrial STA engines while intentionally excluding complex industrial file formats such as Liberty and SDC.

## Architecture

```mermaid
graph TD
    A[Netlist] --> B[Netlist Parser]
    C[Tech Library] --> D[TechLib Parser]
    B --> E[Timing Graph Builder]
    D --> E
    E --> F[Topological Sort]
    F --> G[Arrival Time Propagation]
    G --> H[Required Time Propagation]
    H --> I[Slack Computation]
    I --> J[Critical Path Extraction]
    J --> K[Timing Reports]
```

## Timing Graph Visualization

![Critical Path Visualization](docs/critical_path.png)

## Features

- ✅ Pin-level timing graph construction
- ✅ Topological sorting
- ✅ Arrival time propagation
- ✅ Required time propagation
- ✅ Slack computation
- ✅ Critical path extraction
- ✅ JSON technology library
- ✅ GoogleTest validation
- ✅ Graphviz visualization

## Algorithms

### Forward Propagation (Arrival Time)
Uses `max()` across all converging paths to properly handle reconvergent fanout. 
`AT(node) = max(AT(predecessor) + delay)`

### Backward Propagation (Required Time)
Uses `min()` across diverging paths based on the requested clock period constraint.
`RT(node) = min(RT(successor) - delay)`

### Critical Path Extraction
Traces the path of minimum slack (`RT - AT`) backwards through the timing DAG.

## Example Input

```text
INPUT IN
INPUT CLK

INV U1 IN N1
NAND2 U2 IN N1 N2
DFF U3 CLK N2 OUT

OUTPUT OUT
```

## Technology Library

```json
{
  "INV": {
    "delay": 0.05
  },
  "NAND2": {
    "delay": 0.12
  },
  "DFF": {
    "delay": 0.0
  }
}
```

## Example Output

### Timing Report
```text
====================================
Timing Report
====================================

Clock Period          : 5.000 ns
Worst Slack           : 4.830 ns
Critical Path Delay   : 0.170 ns

------------------------------------
Critical Path
------------------------------------
IN
  |
  V
U1:A
  |
  V
U1:Y
  |
  V
U2:B
  |
  V
U2:Y
  |
  V
U3:D
```

### Slack Summary
```text
Node                AT        RT        Slack
--------------------------------------------------
IN                  0.000     4.830     4.830
CLK                 0.000     5.000     5.000
U1:A                0.000     4.830     4.830
U1:Y                0.050     4.880     4.830
U2:A                0.000     4.880     4.880
U2:B                0.050     4.880     4.830
U2:Y                0.170     5.000     4.830
U3:CLK              0.000     5.000     5.000
U3:D                0.170     5.000     4.830
U3:Q                0.000     inf       inf
OUT                 0.000     inf       inf
```

## Validation

| Test                 | Status |
| -------------------- | :----: |
| Simple Chain         |   ✅   |
| Reconvergent Fanout  |   ✅   |
| Register-to-Register |   ✅   |
| GoogleTest           |   ✅   |
| GitHub Actions       |   ✅   |

## Benchmarks

*Note: Benchmarks run on a single core for algorithmic validation.*

| Circuit       | Gates | Analysis Time |
| ------------- | ----: | ------------: |
| Chain         |     5 |       0.03 ms |
| Reconvergent  |    14 |       0.08 ms |
| Register Path |    22 |       0.11 ms |

## Repository Structure

```
static-timing-analysis-engine/
├── src/
│   ├── core/       # Node, Edge, TimingGraph, Circuit
│   ├── parser/     # Netlist and TechLib Parsers
│   ├── analysis/   # SetupAnalysis, TopoSort, AT/RT Propagation
│   └── output/     # ReportWriter
├── tests/          # GoogleTest suite
├── testcases/      # Sample netlists and techlibs
└── scripts/        # Python visualization scripts
```

## Engineering Decisions

- **Why a Pin-Level Graph?** Real STA tools model timing arcs from input pins to output pins, rather than gate-to-gate. This properly handles gates where delay varies by input pin and creates a technically accurate timing DAG.
- **Why Topological Sort?** Propagating arrival times requires predecessors to be fully resolved. Topological sort guarantees O(V + E) linear time processing for the entire DAG.
- **Why Fixed-Delay Model?** The focus of this project is graph algorithms and timing propagation. Adding slew-and-load dependent delay models (NLDM) increases parser/interpolation complexity without changing the underlying DAG math.
- **Why C++?** Graph algorithms (especially on multi-million gate ICs) require exact memory control and high performance. C++ is the industry standard for EDA tools.

## Future Work / Out of Scope

The following are explicitly omitted to maintain focus on core algorithmic complexity:
- Liberty (`.lib`) and SDC parsing
- Verilog netlist parsing
- Multi-corner / Multi-mode analysis
- On-Chip Variation (OCV)
- Crosstalk and Noise analysis
- Clock Tree Synthesis (CTS)

## Interview Q&A

**Q: How do you handle sequential loops (e.g., a state machine)?**
A: Sequential elements (Flip-Flops) act as boundaries in STA. The Q pin is modeled as a "Virtual Primary Input" and the D pin as a "Virtual Primary Output". This breaks all sequential loops, reducing the problem to purely combinational timing DAGs that can be topologically sorted.

**Q: How does the engine handle reconvergent fanout?**
A: During Arrival Time (forward) propagation, a node's AT is strictly the `max()` of all incoming paths (`AT(pred) + delay`). During Required Time (backward) propagation, a node's RT is strictly the `min()` of all outgoing paths (`RT(succ) - delay`).

**Q: How is the critical path found?**
A: We first find the endpoint (Primary Output or Flip-Flop D pin) with the lowest Slack. From there, we trace backward, always following the incoming edge whose `(predecessor_AT + edge_delay)` equals the current node's `AT`.
