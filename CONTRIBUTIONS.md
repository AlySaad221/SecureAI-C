# Sentrix contributions

## Verified GitHub history

The five commits on `main` through [`19e5dd2`](https://github.com/AlySaad221/SecureAI-C/commit/19e5dd2c00ad98760744179718ded079fa9933fe) are attributed by GitHub to [@AlySaad221](https://github.com/AlySaad221). These are Git commit attributions, not a claim that one person did all the team work. The reviewed commits contain no co-author trailers.

| Commit | GitHub author | What changed |
| --- | --- | --- |
| [`19e5dd2`](https://github.com/AlySaad221/SecureAI-C/commit/19e5dd2c00ad98760744179718ded079fa9933fe) | @AlySaad221 | Sentrix release update: Windows GUI, CLI, local replies, Ollama integration changes, and 19 offline checks. |
| [`703a1dc`](https://github.com/AlySaad221/SecureAI-C/commit/703a1dca2f5d1846536196abaea41ec24994aaa6) | @AlySaad221 | Windows setup and launch documentation. |
| [`e653fb7`](https://github.com/AlySaad221/SecureAI-C/commit/e653fb73fb76ff7ee74dc397eeb23f902386a9a6) | @AlySaad221 | Made the GCC setup script work from the repository checkout without overwriting VS Code settings. |
| [`9ce783c`](https://github.com/AlySaad221/SecureAI-C/commit/9ce783ccc7a187cc2f6f797f0594fc1e1627c60e) | @AlySaad221 | Published the C source, build configuration, tests, and examples. |
| [`bfa0a2c`](https://github.com/AlySaad221/SecureAI-C/commit/bfa0a2c6faa92ca5b355e6335883c365bc581184) | @AlySaad221 | Initialized the repository with a README. |

## Team work plan mapped to the current C version

The original plan assigned one task to each of eight numbered members. It described a Python/Tkinter prototype; the submitted Sentrix repository uses C, Win32, and WinHTTP. The table keeps the original role numbers and maps them to the current code. Role numbers are not confirmed names, and linked source files show where a component lives, not who authored it.

| Plan owner | Planned responsibility | Evidence in the current version |
| --- | --- | --- |
| Member 1 | CLI and request routing | [`cli.c`](cli.c) runs the terminal input loop; [`core.c`](core.c) provides the shared request handler. |
| Member 2 | Prompt validation | [`core.c`](core.c) screens questions and note text before model requests; [`tests.c`](tests.c) contains offline checks. |
| Member 3 | Read-only notes | [`core.c`](core.c) reads from the allowed notes folder with file type and size limits; see [`tests.c`](tests.c). |
| Member 4 | Local model connection | [`model.c`](model.c) connects to Ollama on loopback with WinHTTP instead of a `curl` subprocess. |
| Member 5 | Desktop interface | [`gui.c`](gui.c) implements the Win32 window, example controls, request input, and result panel. |
| Member 6 | Responsive GUI execution | [`gui.c`](gui.c) uses a worker thread for requests and hands results back to the window. |
| Member 7 | Audit logging and outcomes | [`core.c`](core.c) records the time, action, and outcome without logging prompt or reply text. |
| Member 8 | Integration and setup | [VS Code launch profiles](.vscode/launch.json), [GCC setup](setup-gcc.ps1), and [launch documentation](START-HERE.txt). |

The team can confirm each role's actual owner and cite any original commit, pull request, or project artifact. Work done outside Git can be credited as such without changing historical commit authors. The offline checks do not verify a live Ollama response.
