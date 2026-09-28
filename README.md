# WebBrowserEngine

An attempt to build a Chromium-like web rendering engine from scratch in modern C++.

```cpp
#include <iostream>

int main() {
    std::cout << "Building a Chromium-like Web Rendering Engine in C++!\n";
    return 0;
}
```

---

## Architecture & Pipeline Roadmap

```text
HTML / CSS Source
       │
       ▼
[1. Tokenizer] ────────► [2. DOM Tree Builder]
                              │
                              ├──► [3. Script Executioner (V8 Engine)]
                              │
[4. CSS Tokenizer] ────► [5. CSSOM Parser]
                              │
                              ▼
                     [6. Style Computation (Cascade)]
                              │
                              ▼
                     [7. Render Tree]
                              │
                              ▼
                     [8. Layout (Box Model: x, y, w, h)]
                              │
                              ▼
                     [9. Paint & Rasterization]
```

### Flow of Engine Checklist

- [x] **Tokenizer (Lexical Parser)**
  - [x] Character stream reader with `reconsume()` operation
  - [x] 13 core HTML5 WHATWG states
  - [x] DOCTYPE recognition (`<!DOCTYPE html>`)
  - [x] Start & End tags with lowercase normalization
  - [x] Attribute parsing (Boolean & Key-Value pairs with double quotes, single quotes, unquoted)
  - [x] Full inline CSS string preservation (`style="..."`)
  - [x] Self-closing / void elements (`<img .../>`, `<br/>`)
  - [x] Character Coalescing (contiguous text merged into clean single tokens)
  - [x] Stream termination with `EOFToken`

- [x] **DOM Tree Creation (HTML Parser)**
  - [x] N-ary `Node` hierarchy (`Document`, `Element`, `Text`, `Comment`)
  - [x] Parent-child wiring (`append_child` with back-pointers)
  - [x] Stack of Open Elements algorithm
  - [x] Backward-search auto-closing error recovery
  - [x] Self-closing and void tag bypassing (`img`, `br`, `hr`, `input`, `meta`, `link`)
  - [x] Attribute helper methods (`has_attribute`, `get_attribute`)
  - [x] Parsed CSS styles attached directly to `Node` (`node->styles`, `node->get_style`)
  - [x] Recursive DOM tree visualizer (`print_tree`)

- [x] **CSS Pipeline (CSSOM & Inline Styling)**
  - [x] CSS Data structures (`Property`, `Style`, `StyleSheet` in `cssdom/stylesheet.hpp`)
  - [x] Delimiter-based CSS parser (`consume_until`, `skip_whitespace`, `trim`)
  - [x] Selector extraction (`h1`, `.card`, `#title`)
  - [x] Declaration block parsing (`name : value;`)
  - [x] Inline `style="..."` auto-parsing and attachment during DOM construction

- [ ] **Style Computation (The Cascade)**
  - [ ] Selector Matcher (matching tags, `.classes`, and `#ids` to DOM nodes)
  - [ ] Cascade priority (User-Agent defaults < Stylesheets < Inline `style="..."`)
  - [ ] Final `ComputedStyle` resolution per node

- [ ] **Script Executioner with Async & V8**
  - [ ] Detect `<script>`, `<script async>`, `<script defer>`
  - [ ] Extract and buffer JavaScript code
  - [ ] Embed Google V8 runtime (`v8::Isolate`, `v8::Context`)
  - [ ] Synchronous parser-blocking execution
  - [ ] Deferred script execution queue

- [ ] **Render Tree Construction**
  - [ ] Drop non-visual nodes (`<head>`, `<script>`, `<style>`, `display: none`)
- [ ] **Layout (Reflow & Box Model)**
  - [ ] Calculate `x, y, width, height` for every render box
- [ ] **Layer Tree**
- [ ] **Paint & Rasterization**
- [ ] **Composition**

---

## Project Structure

```text
webbrowserengine/
├── tokenizer/
│   ├── token.hpp          # Token definitions & TokenType enum
│   ├── tokenizer.hpp      # HTML5 tokenizer state machine & Cursor
│   ├── main.cpp           # Engine test driver & runner
│   └── example.html       # Sample HTML test page
├── dom/
│   ├── node.hpp           # DOM Node struct & attribute helpers
│   └── tree_builder.hpp   # Stack-based Tree Construction parser
└── cssdom/
    ├── stylesheet.hpp     # Property, Style, and StyleSheet structs
    └── cssparser.hpp      # CSS lexer and rule parser
```

---

## How to Build & Run

From the project root:

```bash
clang++ -std=c++17 -I. tokenizer/main.cpp -o tokenizer/engine && ./tokenizer/engine
```
