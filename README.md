# C + plain HTTP server — a SPARC Cloud template

A minimal HTTP server in **C** with POSIX sockets and no library: `/healthz` and a page. Build with CMake; the start command is set in `sparc.json`.

```
server.c                            the server: one connection at a time
CMakeLists.txt                      how to build it (CMake)
sparc.json                          tells SPARC Cloud how to run this (port, health check, start command)
```

## Run it on your computer

You need C (gcc) and CMake installed.

```sh
cmake -B build && cmake --build build && ./build/server
```

Then open http://localhost:8080 . The health check is http://localhost:8080/healthz .

## Deploy on SPARC Cloud

1. Dashboard → **Templates** → *C + plain HTTP server* → **Create my copy on GitHub**. GitHub opens: choose your account (or
   your startup's organization) and a repository name, then **Create repository**. The copy is yours: change anything.
2. Back in the dashboard: **I've created it** → pick your new repository (press **Refresh** if you don't see it).
3. Check the review screen (port 8080, health check `/healthz`) and press **Create**.
4. SPARC Cloud builds and deploys it. Every push to your repository builds a new version (see the app's
   **Auto-deploy** tab to deploy those automatically).

SPARC Cloud builds it **without a Dockerfile**: it reads the CMakeLists.txt project files, installs C (gcc) and CMake with
Railpack, and runs it on port 8080 as user 1000 (not root). The build has 2 CPU and 4 GiB of memory.

## Change things

- Routes and pages: the file in the table above (`main.go`, `src/main.rs`, …).
- Add a dependency, then commit the lock file it changes (`go.sum`, `Cargo.lock`, `packages.lock.json`, `pom.xml`).
- Keep `/healthz`: without it the health check fails.
- Settings from the dashboard arrive as environment variables.

## Licence

MIT (see `LICENSE`). The copy you made is yours.
