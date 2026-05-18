## Summary

- describe the behavior change
- describe any test updates
- describe any documentation updates
- describe any known follow-up work

## Validation

- [ ] `cmake --build --preset macos` or `cmake --build --preset linux`
- [ ] `ctest --test-dir <build-dir> --output-on-failure`
- [ ] docs updated if build, CLI, or contributor workflow changed

## Notes for Reviewers

- call out any expected PlantUML output drift
- call out any LLVM/Clang environment assumptions
