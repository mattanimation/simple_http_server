# SERVE DEEZ

A simple HTTP 1.1 server for learning purposes, written in c, from scratch.

## Features
 - simple file serving
 - simple config
 - simple REST endpoint example handlers

## Dependencies
- `c std libs`
- `gcc`
- `make`

## Build
- `make` (tested on osx)

## Run

### Examples
- default `./bin/servedeez`
- set port `./bin/servedeez 3534`
- set root folder `./bin/servedeez "./web"`
- GET from home `curl --location http://localhost:8080/`
- GET from api `curl --location http://localhost:8080/hello/3?arg_1=3&arg_2=four`
- GET from home page `curl --location http://localhost:8080/index.html`

### Defaults
- port `3435`
- directory `./www`

### Args
- port (e.g. `3534`)
- directory (e.g `./web`)

## Clean
- `make clean`

### Inspiration
- Low Level Learning Courses