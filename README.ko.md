[English](README.md)

# minishell

C로 구현한 bash 유사 셸입니다. 42 Seoul 팀 프로젝트 — 2인 팀.

## 기능

- readline 기반 인터랙티브 프롬프트 및 명령어 히스토리
- 파이프 — `cmd1 | cmd2 | cmd3`
- 리다이렉션 — `<`, `>`, `>>`
- 히어독 — `<<`
- 환경 변수 확장 — `$VAR`, `$?`
- 시그널 처리 — `Ctrl-C`, `Ctrl-D`, `Ctrl-\`
- 빌트인 7개: `echo` (`-n`), `cd`, `pwd`, `export`, `unset`, `env`, `exit`
- 해시맵 기반 환경 변수 저장소 — O(1) 조회

## 빌드 및 실행

```bash
make
./minishell
```

## 팀

| | GitHub | 담당 |
|---|---|---|
| **sypyeon** | [@sypyeon](https://github.com/sypyeon) | 파싱 · 환경 변수 확장 · 파이프 및 리다이렉션 실행 |
| **seungsikchi** | [@seungsikchi](https://github.com/seungsikchi) | 빌트인 7개 · 해시맵 기반 환경 변수 관리 |

> 히어독은 공동 구현.
