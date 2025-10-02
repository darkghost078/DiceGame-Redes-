# Dice Game Client-Server

This project implements a simple **client-server dice game**.  
The goal of the game is for players to roll dice and try to stay as close as possible to a target result.

## Project Structure

- **mainClient.c** — Entry point for the client application.  
- **funcClient.c / funcClient.h** — Functions and utilities used by the client.  
- **mainServer.c** — Entry point for the server application.  
- **funcServer.c / funcServer.h** — Functions and logic used by the server.  
- **Makefile** — Automates the build process for both executables.

## Compilation

The project is designed to be compiled with **gcc** and managed with `make`.  
This will generate two executables:  

- `client.out` — the client program.  
- `server.out` — the server program.  

## Usage

1. Start the server:  
   ```bash
   ./server.out

2. Start the client:  
   ```bash
   ./client.out