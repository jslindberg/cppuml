# Security Policy

## Reporting a Vulnerability

Please do not report unpatched security vulnerabilities in public GitHub issues.

Until a dedicated security contact is published, report vulnerabilities privately
to the project maintainer through a direct trusted channel. Include:

- a clear description of the issue
- affected versions or commit range if known
- reproduction steps or a proof of concept
- any suggested mitigations

You should receive an acknowledgement as soon as practical, followed by status
updates as triage progresses.

## Supported Versions

This project is in an early public-release stage.

Security fixes are expected to land on the default development branch first.
If tagged releases are published later, this policy should be updated to list
supported release lines explicitly.

## Scope Notes

Useful reports generally include:

- unsafe file handling
- command-line parsing flaws with security implications
- malformed input cases that create unsafe execution paths
- dependency or packaging issues that materially affect end users

Reports that are purely theoretical and not actionable may be closed after review.
