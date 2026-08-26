# crypto-tracker

A command-line tool that fetches live cryptocurrency prices and 24-hour change data from the CoinGecko API, for one or more coins at a time.

```
$ ./tracker bitcoin ethereum solana
bitcoin   : $ 78971.00 ( -1.75%)
ethereum  : $  2462.96 ( -1.37%)
solana    : $    96.88 ( -4.38%)
```

## Requirements

- [libcurl](https://curl.se/libcurl/) — HTTP requests
- [cJSON](https://github.com/DaveGamble/cJSON) — JSON parsing
- A free CoinGecko demo API key ([get one here](https://www.coingecko.com/en/api))

On macOS with Homebrew:
```
brew install curl cjson
```

## Setup

Export your CoinGecko API key as an environment variable before running:
```
export CoinGecko_API_Key=your_real_key_here
```

Add this to your shell profile (`~/.zshrc` or `~/.bashrc`) to make it persist across terminal sessions.

## Build

```
make
```

This compiles `http.c`, `json.c`, and `main.c` separately and links them into a single `tracker` binary.

To clean build artifacts:
```
make clean
```

## Usage

```
./tracker <coin1> [coin2] [coin3] ...
```

Coin names must match CoinGecko's own coin IDs (e.g. `bitcoin`, `ethereum`, `solana` — not ticker symbols like `BTC`).

Examples:
```
./tracker bitcoin
./tracker bitcoin ethereum solana
```

## Behavior

- **No arguments** — prints usage instructions and exits.
- **Missing API key** — prints an error telling you to set `CoinGecko_API_Key`, exits without making a request.
- **All coin names invalid** — CoinGecko returns an empty response; the tool detects this and reports that no data was found.
- **Some coin names invalid (mixed valid/invalid)** — CoinGecko silently omits unrecognized coins from its response rather than erroring. The tool detects the mismatch between how many coins were requested and how many were returned, and prints a warning after showing the results it did get.
- **Request failure** (network issue, timeout, DNS failure) — prints the underlying curl error and exits without attempting to parse a response.

## Known limitations

- Prices are in USD only; no support for other display currencies.
- No retry logic on transient network failures — a failed request simply exits with an error.
- The response buffer grows dynamically (via `realloc`), so there's no hard cap on how many coins can be requested at once, but very large requests haven't been stress-tested.
- Coin name validation happens entirely on CoinGecko's side; the tool doesn't maintain its own list of valid coin IDs.

## Project structure

```
main.c    — argument parsing, orchestration, buffer lifecycle
http.c/h  — HTTP request handling (libcurl), response buffer (struct Buffer)
json.c/h  — JSON parsing and formatted output (cJSON)
Makefile  — build rules
```

---

Built by [Alexander Lee](https://github.com/alexanderlee2008).