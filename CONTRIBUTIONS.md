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

## Team responsibilities

The eight roles follow the team-provided order and are mapped to the C/Win32 Sentrix implementation. Each member owns one component, one focused verification task, and the explanation of that task at the discussion. These are assigned responsibilities, not claims of historical commit authorship or completed verification.

| # | Member | Component and scope | Verification to own |
| --- | --- | --- | --- |
| 1 | Aly Saadeldin Saad | **CLI and request routing.** Terminal input, command handling, and handoff to the shared request handler. [`cli.c`](cli.c), [`core.c`](core.c) | Run `/help` and an unsupported command; explain how they are routed and what the CLI returns. |
| 2 | Jomana Hany | **Prompt validation.** Explain how the same screening rules are used for question and note text, and where the rule-based approach is limited. [`core.c`](core.c), [`tests.c`](tests.c) | Rerun the existing offline validation checks and explain what they verify and what they do not establish. |
| 3 | Marina Mourad | **Read-only notes.** File access policy and how an eligible note reaches the request handler. [`core.c`](core.c), [`tests.c`](tests.c) | Read a normal note and verify that an oversized fixture is rejected. Explain the size limit. |
| 4 | Jomana Ahmed | **Local model connection.** WinHTTP request to Ollama and handling of responses and service errors. [`model.c`](model.c) | On Windows, verify one ordinary model reply with Ollama available and a clear error when the service and automatic startup are unavailable. |
| 5 | Karim Sherif Ibrahim | **Desktop interface.** Example selection, request input and output display in the Win32 GUI. [`gui.c`](gui.c) | Select an ordinary example, edit it, run it, and confirm that the response is shown in the result panel. |
| 6 | Karim Sherif Sobhy | **Responsive GUI execution.** Worker-thread lifecycle, handoff of the result to the window, and Run-button state. [`gui.c`](gui.c) | During a slow request, verify that the window responds, a second request is not started, and Run is re-enabled on completion. |
| 7 | Kermina Kirollos | **Audit logging and outcomes.** Record the time, action and result without storing prompt or reply content. [`core.c`](core.c) | Inspect a local test log after requests with different outcomes and confirm that it contains no prompt or reply text. |
| 8 | Mohamed Elbayoumy | **Integration and setup.** VS Code launch profiles, GCC setup, and handoff instructions for the two interfaces. [VS Code profiles](.vscode/launch.json), [GCC setup](setup-gcc.ps1), [launch guide](START-HERE.txt) | From a fresh Windows checkout, follow the setup guide and confirm that both the CLI and GUI start. Record any setup limitation. |

To add personal GitHub evidence, link each member's genuine commit or pull request once available. Work done outside Git can be credited with the relevant artifact or test record. The offline suite does not establish that a live Ollama response works.
