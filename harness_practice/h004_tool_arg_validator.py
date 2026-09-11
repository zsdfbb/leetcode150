"""
Harness 刷题 #4 —— 工具调用参数校验（简化 JSON Schema + 类型收窄）

背景：Agent 循环里最容易出错的一步：模型输出的参数是文本拼出来的，类型可能错乱
（"50" 传给 integer 字段）、缺必填、带多余字段。Harness 会在真正调用工具前做
一次"参数加固"（coerce / strip / default），这道题模拟的就是这个校验器。

题目描述：
实现 validate_tool_args(tool, args_text)。
- tool 是简化版 JSON Schema：
    {
      "properties": {field: {"type": ..., "default": ...}},
      "required":   [field, ...],
    }
- args_text 是模型输出的原始 JSON 字符串。
返回：
    {
      "normalized": {...},   # 加固后的参数（只含 properties 内字段）
      "errors":     [...],   # 校验错误（缺必填 / 无法收窄 / JSON 非法）
      "dropped":    [...],   # 被静默丢弃的 schema 之外字段
    }

支持类型与收窄规则（type）：
- string   : 已是 str 原样；int/float 转 str；bool / null 报错
- integer  : 12 / 12.0 / "12" → 12；无效字符串、"3.5" → 报错
- number   : int/float/"3.5" → 数字
- boolean  : true/false；字符串 "true"/"1"/"yes"/"on" → True，"false"/"0"/"no"/"off" → False
- null     : 只接受 None
- array    : 列表；逐元素按 items.type 收窄（默认 items.type=string），坏元素跳过

其它规则：
- required 字段缺失 → 报错
- properties 之外的字段 → 进 dropped，不参与调用
- 有 default 且字段未出现 → 填入 default
- 无法收窄的字段 → 记入 errors，不进 normalized

示例：
    tool = {
      "properties": {
        "file":      {"type": "string"},
        "max_lines": {"type": "integer", "default": 100},
        "overwrite": {"type": "boolean"},
      },
      "required": ["file"],
    }
    validate_tool_args(tool, '{"file":"a.txt","max_lines":"50","extra":1}')
    # normalized={"file":"a.txt","max_lines":50}, dropped=["extra"], errors=[]

考察：类型系统（isinstance / bool 是 int 子类！）、JSON 解析容错、数据清洗
      回公司的真实场景：模型给 "max_lines":"50" 不能直接把字符串塞给工具。
"""

import json


def _coerce(value, type_, path):
    if type_ == "string":
        if isinstance(value, str):
            return value
        if isinstance(value, (int, float)) and not isinstance(value, bool):
            return str(value)
        raise ValueError(f"property '{path}': cannot coerce {value!r} to string")

    if type_ == "integer":
        if isinstance(value, bool):
            raise ValueError(f"property '{path}': cannot coerce bool {value!r} to integer")
        if isinstance(value, int):
            return value
        if isinstance(value, float):
            if value.is_integer():
                return int(value)
            raise ValueError(f"property '{path}': {value!r} is not an integer")
        if isinstance(value, str):
            try:
                f = float(value.strip())
            except ValueError:
                f = float("nan")
            if f.is_integer():
                return int(f)
            raise ValueError(f"property '{path}': cannot coerce {value!r} to integer")
        raise ValueError(f"property '{path}': cannot coerce {value!r} to integer")

    if type_ == "number":
        if isinstance(value, bool):
            raise ValueError(f"property '{path}': cannot coerce bool to number")
        if isinstance(value, (int, float)):
            return value
        if isinstance(value, str):
            try:
                return float(value.strip())
            except ValueError:
                raise ValueError(f"property '{path}': cannot coerce {value!r} to number")
        raise ValueError(f"property '{path}': cannot coerce {value!r} to number")

    if type_ == "boolean":
        if isinstance(value, bool):
            return value
        if isinstance(value, str):
            s = value.strip().lower()
            if s in ("true", "1", "yes", "on"):
                return True
            if s in ("false", "0", "no", "off"):
                return False
        raise ValueError(f"property '{path}': cannot coerce {value!r} to boolean")

    if type_ == "null":
        if value is None:
            return None
        raise ValueError(f"property '{path}': cannot coerce {value!r} to null")

    if type_ == "array":
        if not isinstance(value, list):
            raise ValueError(f"property '{path}': expected a list, got {type(value).__name__}")
        items_type = "string"   # items 缺省按 string
        coerced = []
        for idx, item in enumerate(value):
            try:
                coerced.append(_coerce(item, items_type, f"{path}[{idx}]"))
            except ValueError:
                continue       # 坏元素跳过
        return coerced

    raise ValueError(f"property '{path}': unknown type {type_!r}")


def validate_tool_args(tool, args_text):
    properties = tool["properties"]
    required = tool.get("required", [])

    try:
        args = json.loads(args_text)
    except json.JSONDecodeError as e:
        return {"normalized": {}, "errors": [f"invalid JSON: {e.msg}"], "dropped": []}
    if not isinstance(args, dict):
        return {"normalized": {},
                "errors": [f"expected JSON object, got {type(args).__name__}"],
                "dropped": []}

    normalized, errors = {}, []
    for name, spec in properties.items():
        if name in args:
            try:
                normalized[name] = _coerce(args[name], spec["type"], name)
            except ValueError as e:
                errors.append(str(e))
        elif name in required:
            errors.append(f"missing required property '{name}'")
        elif "default" in spec:
            normalized[name] = spec["default"]

    for r in required:
        if r not in properties:
            errors.append(f"required property '{r}' is not declared in schema")

    dropped = [k for k in args if k not in properties]
    return {"normalized": normalized, "errors": errors, "dropped": dropped}


def test():
    tool = {
        "properties": {
            "file":      {"type": "string"},
            "max_lines": {"type": "integer", "default": 100},
            "overwrite": {"type": "boolean"},
            "ratio":     {"type": "number"},
            "tags":      {"type": "array", "items": {"type": "string"}},
        },
        "required": ["file"],
    }

    # 1) 类型收窄 + 剥离多余字段
    r = validate_tool_args(tool, '{"file":"a.txt","max_lines":"50","overwrite":true,"extra":1}')
    assert r["normalized"] == {"file": "a.txt", "max_lines": 50, "overwrite": True}
    assert r["dropped"] == ["extra"] and r["errors"] == []
    print("✓ 收窄 + strip extra")

    # 2) 缺必填 + default 填充
    r = validate_tool_args(tool, "{}")
    assert r["normalized"] == {"max_lines": 100}
    assert r["errors"] == ["missing required property 'file'"]
    print("✓ 缺必填报错 + default 填充")

    # 3) 无法收窄
    r = validate_tool_args(tool, '{"file":"a","max_lines":"abc"}')
    assert r["normalized"] == {"file": "a"}
    assert any("max_lines" in e for e in r["errors"])
    print("✓ 无法收窄 -> 报错")

    # 4) int→string / number 字符串
    r = validate_tool_args(tool, '{"file":123,"ratio":"2.5"}')
    assert r["normalized"]["file"] == "123" and r["normalized"]["ratio"] == 2.5
    print("✓ int→string / number 收窄")

    # 5) 布尔字符串
    r = validate_tool_args(tool, '{"file":"a","overwrite":"true"}')
    assert r["normalized"]["overwrite"] is True
    r = validate_tool_args(tool, '{"file":"a","overwrite":"nope"}')
    assert "overwrite" not in r["normalized"] and any("overwrite" in e for e in r["errors"])
    print("✓ boolean 收窄")

    # 6) 数组逐元素收窄，坏元素跳过
    r = validate_tool_args(tool, '{"file":"a","tags":["x",1,true]}')
    assert r["normalized"]["tags"] == ["x", "1"]
    assert r["errors"] == []
    print("✓ 数组逐元素收窄")

    # 7) 非法 JSON / 非对象
    r = validate_tool_args(tool, "not json at all")
    assert r["errors"] and not r["normalized"]
    r = validate_tool_args(tool, "[1,2]")
    assert r["errors"] == ["expected JSON object, got list"]
    print("✓ 非法 JSON / 非对象")

    print("\n全部用例通过！")


if __name__ == "__main__":
    test()