# Harness 风格刷题（补充题库）

针对 Harness 工程笔试的六类考点，原创补充 6 道非 LeetCode 工程题，
与仓库里已有的 Top Interview 150 题互补（第 6 类普通 LeetCode 题库已覆盖，不再重复）。

每题一个 `.py`：题目 + 规则在模块 docstring，底部 `test()` 可运行验证。

```bash
python3 h001_cli_arg_parser.py   # 跑某一题的用例
```

| 文件 | 主题 | 对应考点类别 | 核心考察点 |
|------|------|--------------|------------|
| h001_cli_arg_parser | 命令行参数解析 | ① 文本/状态机（兼③工具调用解析） | 状态机、连写/缺值/`--`边界、三通道造型 |
| h002_csv_parser | CSV 解析器 | ① 文本/状态机 | 引号/转义/多行字段、错误边界 |
| h003_longest_match_tokenizer | 最长匹配切分 + 敏感词替换 | ② BPE 贪心分词 | 最长优先贪心、Trie、不重扫 |
| h004_tool_arg_validator | 工具参数校验（简化 JSON Schema） | ③ Agent 循环 | 类型收窄、strip extra、default、JSON 容错 |
| h005_context_compressor | 上下文窗口压缩 | ④ 上下文管理 | token 预算分配、保 system/最新、截断 |
| h006_dag_scheduler | 依赖任务调度器 | ⑤ 调度/并发 | 拓扑就绪、并发上限、失败重试、超时 |

## 衍生自你给的六类示例

1. `h001` 是你的 #1 文本格式化的"解析向"变体（状态机换到命令参数）
2. `h003` 是你的 #2 最长匹配分词的变体（敏感词替换 + Trie 优化）
3. `h004` 是你的 #3 Agent 任务循环里"参数校验"这一环的独立考题
4. `h005` 是你的 #4 上下文窗口管理的确定性实现（可测）
5. `h006` 是你的 #5 简单调度的确定性实现（DAG + flaky 重试 + 超时）