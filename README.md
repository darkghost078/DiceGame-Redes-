# Dice Game Client-Server

This project implements a simple **client-server dice game**.  
The goal of the game is for players to roll dice and try to stay as close as possible to a target result.

## Acknowledgements

Project created by:

-   000Volk000 -> [Darío Martínez Kostyuk](https://github.com/000Volk000) (p32makod@uco.es)
-   darkghost078 -> [David Martínez Molina](https://github.com/darkghost078) (i32marmd@uco.es)

## Project Structure

- **mainClient.c** — Entry point for the client application.  
- **funcClient.c / funcClient.h** — Functions and utilities used by the client.  
- **mainServer.c** — Entry point for the server application.  
- **funcServer.c / funcServer.h** — Functions and logic used by the server.  
- **Makefile** — Automates the build process for both executables.

## Compilation

The project is designed to be compiled with **gcc** and managed with `make`.  
It produces two executables:

- `client.out` — the client program.  
- `server.out` — the server program.  

### Make Usage

- `make` → Builds both executables (`client.out`, `server.out`) and removes intermediate object files.  
- `make client.out` → Builds only the client executable.  
- `make server.out` → Builds only the server executable.  
- `make clean` → Removes only the object files (`.o`).  
- `make rebuild` → Cleans and rebuilds everything from scratch.  

## Usage

- Start the server:  
   ```bash
   ./server.out

- Start the client:  
   ```bash
   ./client.out
