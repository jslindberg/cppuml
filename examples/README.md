# Examples

This directory contains small sample inputs that demonstrate the `cppuml` workflow without requiring the full fixture used by the regression suite.

## Files

- `class_example.cpp` demonstrates a small inheritance and aggregation shape.
- `sequence_example.cpp` demonstrates a small call flow for sequence output.
- `run_examples.sh` runs both examples and writes PlantUML text files to `examples/output/`.

## Run

After building `cppuml`, run:

```sh
./examples/run_examples.sh --cppuml-bin=./build-macos/cppuml
```

On Linux:

```sh
./examples/run_examples.sh --cppuml-bin=./build-linux/cppuml
```

The generated outputs are written to:

```text
examples/output/
```
