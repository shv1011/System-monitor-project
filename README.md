# System Monitor

My first C++ + HTML project. A lightweight system monitor that runs a local web server and displays real-time CPU, memory, and disk usage in the browser.

Sharing it late, but here it is.

## How it works

- A raw HTTP server written in C++ (Winsock2) listens on `localhost:8080`
- It serves the frontend (`index.html`, `style.css`, `script.js`) and a `/stats` endpoint that returns system stats as JSON
- The browser polls `/stats` and updates the UI with live progress bars

## Project structure

```
server/
  main.cpp          # entry point
  http_server.cpp   # raw HTTP server (Winsock2)
  system_stats.cpp  # reads CPU, memory, disk usage
  utils.cpp         # helpers
web/
  index.html        # dashboard UI
  style.css         # styles
  script.js         # polls /stats and updates the page
```

## Build & run

Compile with any C++ compiler that supports Winsock2 (e.g. g++ via MinGW or MSVC):

```bash
g++ server/main.cpp server/http_server.cpp server/system_stats.cpp server/utils.cpp -o build/monitor -lws2_32
```

Then run from the project root (so the server can find the `web/` folder):

```bash
./build/monitor
```

Open `http://localhost:8080` in your browser.

## Notes

- Windows only (uses Winsock2 and Windows APIs for system stats)
- No dependencies beyond the standard library and `ws2_32`
