# Static Timing Analysis Engine

A C++ core engine for Static Timing Analysis (STA), modeling gate-level timing graphs, forward/backward arrival and required time propagation, and critical path extraction.

## Why This Project?

This engine demonstrates the core algorithms that power industrial STA tools (like PrimeTime or OpenSTA) without getting bogged down by extensive format parsing (like `.lib` Liberty files or complex Verilog syntax). It focuses on graph algorithms and topological propagation.

## Architecture

- **Core Data Types**: Nodes, Edges, Pins, Gates, TimingGraph, DelayModel
- **Parsers**: JSON-based Tech Library, custom netlist format
- **Algorithms**: Topological Sort, Arrival Time Propagation, Required Time Propagation, Slack Calculation
- **Output**: Timing Reports mimicking professional formats

## Future Work / Out of Scope

Explicitly omitted to maintain focus on the core propagation algorithm:
- Liberty (`.lib`) parsing
- Standard Design Constraints (SDC) parsing
- Verilog netlist parsing
- Multi-corner / multi-mode analysis
- On-Chip Variation (OCV)
- Crosstalk and Noise analysis
- Clock Tree Synthesis (CTS)
