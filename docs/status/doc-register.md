# 文档改动查询

需要检查某份文档是否与工程同步时，用 Git 查询最后提交和未提交差异。稳定的设计不因时间流逝而自动失效。文件职责见 [索引](../INDEX.md)，本页不保存需要不断刷新的日期表。

从主仓根目录执行。只枚举主仓已跟踪的 Markdown，日期为最后一次提交的作者日期，不含本地编辑。

```bash
git ls-files -- '*.md' | while IFS= read -r file; do
  printf '%s  %s\n' "$(git log -1 --format=%as -- "$file")" "$file"
done | sort
git status --short -- '*.md'
```

怀疑某条事实过时，先查对应的头文件、测试注册、实测记录或明确决定。历史日志按当时路径保留。只有事实变化才触发修改，见 [贡献流程 §4](../../CONTRIBUTING.md)。
