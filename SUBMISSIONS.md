# Judge results

Problem: ACMOJ 1467. All five permitted submissions were used.

| Submission ID | Commit | Build / transport | Result | Score |
| --- | --- | --- | --- | --- |
| 879469 | aa8630e | CMake / HTTPS | Compile Error | 0 |
| 879471 | aa8630e | CMake / SSH port 443 | Compile Error | 0 |
| 879473 | 8b70b6d | GNUmakefile / HTTPS | Compile Error | 0 |
| 879474 | 8b70b6d | GNUmakefile / standard SSH | Compile Error | 0 |
| 879477 | 987beef | Makefile / HTTPS | Compile Error | 0 |

The status API returned only `compile error`, no compiler diagnostics or
testpoint results. The cause remains unknown. Local compilation succeeds
without warnings, including in a clean checkout. The sample, 150 randomized
reference comparisons, and a 500,000-operation stress test pass locally.
The stress test took approximately 0.10 seconds including input preparation
and process execution. Public GitHub repository access was also verified.

Each submitted revision was pushed. Remote branch hashes were checked with
`git ls-remote`. No code changes or pushes were made while judging was active.
