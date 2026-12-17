# npm comparison
Use npm only as an independent comparison: `npm install --ignore-scripts --package-lock-only`,
then `npm ls --all --package-lock-only`. Our order is dependency-first, not npm's network download order.
The graph uses requested ranges as node identities; npm resolves concrete instances, deduplicates and
handles peer/optional dependencies. Cycles have no topological order. Live comparison is not yet verified.
