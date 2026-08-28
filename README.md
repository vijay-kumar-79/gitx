# GitX V1

A Git-like local version control system, built from scratch in C++20. Implements Git's core internals — content-addressable storage, blobs/trees/commits, staging index, history traversal — without using Git's code or libraries.

## What & Why

GitX is an educational tool for understanding how Git works internally. It implements the same fundamental concepts — SHA-256 content addressing, immutable object storage, tree-based directory snapshots, parent-linked commit history — but in a minimal, readable C++20 codebase.

## Architecture

```
CLI (main.cpp) → Command Handlers → Repository API → ObjectStore / Index
                                                              ↓
                                                    Objects (Blob, Tree, Commit)
```

- **CLI Layer:** Parses commands and arguments, dispatches to handlers.
- **Command Layer:** Each command (`init`, `add`, `commit`, etc.) is a standalone function.
- **Repository Layer:** Manages `.gitx/` directory, HEAD, index, and object store.
- **Object Model:** `Blob`, `Tree`, `Commit` inherit from `Object`, each with `serialize()`.
- **Storage:** `ObjectStore` handles content-addressed file storage with SHA-256 keys.
- **Index:** Binary-format staging area mapping file paths to blob hashes + metadata.

## Object Model

### Content-Addressable Storage

Every object is identified by its SHA-256 hash:

```
id = SHA-256(type + "\0" + serialized_content)
```

Same content always produces the same hash. Objects are stored sharded by hash prefix in `.gitx/objects/ab/cdef123...`.

### Blob

A blob stores raw file content only — no filename. Two identically-contented files hash to the same blob.

### Tree

A directory snapshot containing sorted entries of `(mode, type, name, object_id)`:

```
100644 blob abc123 README.md
040000 tree ghi789 src
```

Entries are sorted lexicographically by name for deterministic hashing.

### Commit

```
tree <tree_hash>
parent <parent_hash>        # omitted for root commit
author <author>
timestamp <ISO8601>

<message>
```

Root commits omit the `parent` line. Parent linkage creates the commit history chain.

## Index (Staging Area)

Binary-format file at `.gitx/index` mapping file paths to blob hashes with metadata:

- Version header (`GITX_INDEX_VERSION=1`)
- Per-entry: blob_id (64 bytes), file_size (4 bytes), mtime (8 bytes), path (length-prefixed)

## HEAD

`.gitx/HEAD` holds the commit hash of the current HEAD. Empty before the first commit.

## Status Algorithm

1. Collect working tree files (excluding `.gitx/`).
2. Load index entries.
3. If HEAD exists, parse its commit → tree → entries.
4. For each index entry: re-hash the file. If changed → "not staged". If new/staged → "staged".
5. For each working tree file: if not in index → "untracked".

## Commit Flow

1. Parse `-m` message (error if missing).
2. Build tree from index entries (group by directory, recurse).
3. Read HEAD as parent (omit for root).
4. Create `Commit` object with tree, parent, author, timestamp, message.
5. Write commit to object store.
6. Update HEAD.

## Log Traversal

Walk from HEAD: read commit → print → follow `parent` link → repeat until no parent.

## Build Instructions

```bash
# Prerequisites: CMake 3.20+, C++20 compiler (GCC, Clang, or MSVC)
cmake -S . -B build
cmake --build build

# Run tests
cd build && ctest

# Use the executable
./build/gitx help
```

## Usage

```bash
gitx init                          # Create .gitx/ repository
gitx hash-object <file>            # Hash file as a blob
gitx cat-object <id>               # Display object contents
gitx add <path>                    # Stage files
gitx status                        # Show working tree status
gitx write-tree                    # Build tree from index
gitx commit -m "<message>"         # Create a commit
gitx log                           # Show commit history
gitx help                          # List commands
```

### End-to-End Example

```bash
gitx init
echo "Hello World" > hello.txt
gitx status          # Shows hello.txt as untracked
gitx add hello.txt
gitx status          # Shows hello.txt as staged
gitx write-tree      # Prints tree hash
gitx commit -m "Initial commit"
gitx log             # Shows one commit

echo "Hello GitX" > hello.txt
gitx status          # Shows hello.txt as modified
gitx add hello.txt
gitx commit -m "Update greeting"
gitx log             # Shows two commits with parent linkage
```

## Testing

44 automated tests covering:

- **Hash:** SHA-256 correctness, known vectors, binary data, empty input
- **ObjectStore:** write/read/exists, duplicate writes, sharded storage
- **Blob:** content identity, empty/binary content
- **Tree:** deterministic ordering, single/multiple/empty entries
- **Commit:** root vs child commits, serialization, parent linkage
- **Index:** add/update/remove, save/load roundtrip, sorted paths
- **Integration:** init→add→commit→log, two-commit parent linkage

## Limitations

- No branches, checkout, merge, diff, stash, tags
- No remote operations (push/pull/fetch)
- No compression, pack files, or GC
- No rename detection in status
- Uncompressed object storage (for simplicity)

## Roadmap

- **V2:** diff, branch, checkout
- **V3:** merge, stash, tags, reflog
- **V4:** remote push/pull/fetch/clone
- **V5:** commit graph viewer, diff viewer
- **Performance:** pack files, compression, GC

## License

Educational project — no license specified.
