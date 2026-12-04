[한국어](README.ko.md)

# minishell

A bash-like shell implemented in C. 42 Gyeongsan team project — 2 contributors.

## Features

- Interactive prompt with command history (readline)
- Pipes — `cmd1 | cmd2 | cmd3`
- Redirections — `<`, `>`, `>>`
- Heredoc — `<<`
- Environment variable expansion — `$VAR`, `$?`
- Signal handling — `Ctrl-C`, `Ctrl-D`, `Ctrl-\`
- 7 builtins: `echo` (`-n`), `cd`, `pwd`, `export`, `unset`, `env`, `exit`
- Hashmap-based environment variable store — O(1) lookup

## Build & Run

```bash
make
./minishell
```

## Team

| | GitHub | Role |
|---|---|---|
| **sypyeon** | [@sypyeon](https://github.com/sypyeon) | parsing · environment variable expansion · pipe & redirection execution |
| **seungsikchi** | [@seungsikchi](https://github.com/seungsikchi) | 7 builtins · hashmap-based env variable management |

> Heredoc implemented jointly.
