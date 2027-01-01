# Documentation Generation Report

| Metric | Count |
| :--- | ---: |
| Blueprint assets documented | 141 |
| Graphs inspected | 261 |
| Blueprint variables listed | 0 |
| Ability-category Blueprints | 34 |
| Native C++ reflected classes/structs detected | 32 |
| Non-Blueprint assets skipped | 183 |
| Assets with generation errors | 0 |
| Assets skipped by explicit path exclusions / scope guard | 0 |

**Documentation scope:** `/Game/SwordGame` and descendants only.
**Additional excluded package prefixes:** None.
**Asset name filter:** `None` (empty means all Blueprint assets under the target folder).

## Output Locations

- `Blueprints/` — human-readable Blueprint and ability pages, grouped by category.
- `NativeCpp/ClassIndex.md` — best-effort native C++ reflected class inventory.
- `README.md` — generated documentation navigation page.
- `Reports/GenerationReport.md` — this report.
- `Diagnostics/` — optional low-level reports; disabled by default.

## Interpretation and Limitations

- Graph summaries are conservative descriptions based on graph names, node titles, node classes and visible execution connections.
- The generator does not prove runtime execution, determine gameplay intent, or infer correctness from graph topology.
- Complex branches, loops, latent flows, macros, delegates, interface calls and custom C++ nodes may require manual review.
- Component inventory covers Blueprint Simple Construction Script components; native and inherited components may not be included.
- Native C++ scanning is a lightweight header inventory, not a full parser; inspect source before writing implementation claims.
- Only assets under `/Game/SwordGame` are in scope. Dependencies, referencers and parent Blueprint links outside that folder are intentionally omitted.
- The folder boundary is the primary ownership filter. If third-party/imported Blueprint assets have been copied inside this folder, add their package prefixes to `EXCLUDED_PACKAGE_PATH_PREFIXES` at the top of the script.
- This exporter does not reliably infer provenance from the fact that an asset was migrated/copied into the project; use explicit excluded package prefixes for imported content kept inside the project folder.
- Add developer-authored explanations for important gameplay systems before using these pages as interview documentation.

