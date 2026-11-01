# doc-register.md — 文档登记表（git 口径，machine-truth）

> **定位**：状态台账（本类允许日期）。只回答一件事：**哪份文档最久没动**。

> 日期 = 该文件最后一次 commit 的日期，**不是**人工填的「最后更新」——人工填的会撒谎，git 不会。

> `docs/INDEX.md` 管「文件是什么类型」，本文件管「多久没碰」，两者不重复。


## 怎么刷新（文档收口时跑一次，整表重生成）

```bash
for f in $(git ls-files '*.md' | grep -v '^notebook/kaoyan\|^notebook/math\|^learning-408'); do
  printf '%-50s %s\n' "$f" "$(git log -1 --format=%ad --date=short -- "$f")"
done | sort -k2
```

## 登记表（按腐化风险降序）

| 天数 | 最后改动 | 类型 | 文档 |
|---:|---|---|---|
| 8 | 2026-10-23 | 其他 | `graphics/demo/pyapps/rotation/report.md` |
| 3 | 2026-10-28 | Log | `docs/logs/2026-09.md` |
| 3 | 2026-10-28 | Log | `docs/logs/dev-progress-status-2026-10-15.md` |
| 3 | 2026-10-28 | 其他 | `graphics/demo/pyapps/sphere/report.md` |
| 0 | 2026-10-31 | Agent 契约 | `AGENTS.md` |
| 0 | 2026-10-31 | Log | `CHANGELOG.md` |
| 0 | 2026-10-31 | Agent 契约 | `CONTRIBUTING.md` |
| 0 | 2026-10-31 | Status | `NOW.md` |
| 0 | 2026-10-31 | Index | `README.md` |
| 0 | 2026-10-31 | 其他 | `THIRD_PARTY.md` |
| 0 | 2026-10-31 | 其他 | `docs/INDEX.md` |
| 0 | 2026-10-31 | Agent 契约 | `docs/context/agent-context.md` |
| 0 | 2026-10-31 | Design | `docs/design/ue5-pipeline.md` |
| 0 | 2026-10-31 | Log | `docs/logs/2026-10.md` |
| 0 | 2026-10-31 | Log | `docs/logs/math-log.md` |
| 0 | 2026-10-31 | Reference | `docs/reference/baseline-levels.md` |
| 0 | 2026-10-31 | Reference | `docs/reference/eng-competency.md` |
| 0 | 2026-10-31 | Reference | `docs/reference/interview-map.md` |
| 0 | 2026-10-31 | Reference | `docs/reference/learning.md` |
| 0 | 2026-10-31 | Reference | `docs/reference/math-to-code.md` |
| 0 | 2026-10-31 | Runbook | `docs/runbook/doc-checkup.md` |
| 0 | 2026-10-31 | Runbook | `docs/runbook/env-git.md` |
| 0 | 2026-10-31 | Runbook | `docs/runbook/pitfalls.md` |
| 0 | 2026-10-31 | Standard | `docs/standard/01-numerics.md` |
| 0 | 2026-10-31 | Standard | `docs/standard/02-redlines.md` |
| 0 | 2026-10-31 | Standard | `docs/standard/03-test-standard.md` |
| 0 | 2026-10-31 | Standard | `docs/standard/04-test-writing.md` |
| 0 | 2026-10-31 | Standard | `docs/standard/05-traceability.md` |
| 0 | 2026-10-31 | Standard | `docs/standard/README.md` |
| 0 | 2026-10-31 | Status | `docs/status/dev-progress.md` |
| 0 | 2026-10-31 | Status | `docs/status/doc-register.md` |
| 0 | 2026-10-31 | Status | `docs/status/engineering-readiness.md` |
| 0 | 2026-10-31 | 其他 | `graphics/demo/pyapps/tensor-convention.md` |
| — | **未提交** | Reference | `docs/reference/capability-coverage.md` |
| — | **未提交** | Reference | `docs/reference/math-criteria.md` |

## 读法与阈值

- **⚠ = Standard / Reference / Design / Agent 契约 且 ≥ 30 天未动** —— 这类文档过期会直接误导实现与测试，先体检。
- Log 类（`docs/logs/`）天然会「很久没动」，不是问题；Status 类看触发器（`docs/INDEX.md` §3）。
- 天数大**不等于**坏：稳定契约本来就不该常改。判据是「内容是否仍成立」，不是「是否刚被改过」。
