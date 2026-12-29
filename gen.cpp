#include <bits/stdc++.h>
#include <testgen.h>
using namespace std;
using namespace testgen;

struct VarInfo {
  string type = "int";
  long long last_val = 0;
};

int main() {
  ifstream src("src/main.cpp");
  ofstream fout("files/input.in");

  if (!src) {
    cerr << "[gen] Error: Could not open src/main.cpp\n";
    return 1;
  }

  // 1. Read src/main.cpp and strip comments
  string raw((istreambuf_iterator<char>(src)), istreambuf_iterator<char>());
  string code;
  bool in_block = false, in_line = false;
  for (size_t i = 0; i < raw.size(); i++) {
    if (in_block) {
      if (i + 1 < raw.size() && raw[i] == '*' && raw[i + 1] == '/') {
        in_block = false;
        i++;
      }
    } else if (in_line) {
      if (raw[i] == '\n') {
        in_line = false;
        code += '\n';
      }
    } else if (i + 1 < raw.size() && raw[i] == '/' && raw[i + 1] == '*') {
      in_block = true;
      i++;
    } else if (i + 1 < raw.size() && raw[i] == '/' && raw[i + 1] == '/') {
      in_line = true;
      i++;
    } else {
      code += raw[i];
    }
  }

  // 2. Parse variable declarations (scalars & vectors)
  map<string, VarInfo> vars;
  regex decl_re(R"(\b(unsigned\s+long\s+long|long\s+long|int|double|float|char|string)\s+([^;(){}=]+);)");
  for (auto it = sregex_iterator(code.begin(), code.end(), decl_re); it != sregex_iterator(); ++it) {
    string type = (*it)[1].str();
    string list = (*it)[2].str();
    stringstream ss(list);
    string item;
    while (getline(ss, item, ',')) {
      smatch m;
      if (regex_search(item, m, regex(R"([a-zA-Z_][a-zA-Z0-9_]*)"))) {
        vars[m[0].str()] = {type, 0};
      }
    }
  }

  // Match 1D/2D vectors: vector<int> a, vector<vector<long long>> mat
  regex vec_re(R"(\bvector\s*<(?:[^<>]*<\s*)?(unsigned\s+long\s+long|long\s+long|int|double|float|char|string)\s*>+\s*([a-zA-Z_][a-zA-Z0-9_]*))");
  for (auto it = sregex_iterator(code.begin(), code.end(), vec_re); it != sregex_iterator(); ++it) {
    vars[(*it)[2].str()] = {(*it)[1].str(), 0};
  }

  auto gen_value = [&](const string& name, bool is_size = false, long long max_bound = 100) -> string {
    string t = vars.count(name) ? vars[name].type : "int";
    if (t == "string") return next_string((int)next_int(3, 10), "abcde");
    if (t == "char") return string(1, (char)next_int('a', 'z'));
    if (t == "double" || t == "float") {
      ostringstream oss;
      oss << fixed << setprecision(2) << next_double(1.0, 100.0);
      return oss.str();
    }
    long long val = is_size ? next_int(3, 8) : next_int(1, max_bound);
    vars[name].last_val = val;
    return to_string(val);
  };

  // 3. Detect multi-testcase loops: while (t--) or while (--t)
  int testcases = 1;
  string t_var = "";
  smatch tc_match;
  if (regex_search(code, tc_match, regex(R"(while\s*\(\s*(?:--\s*)?([a-zA-Z_][a-zA-Z0-9_]*)(?:\s*--)?\s*\))"))) {
    t_var = tc_match[1].str();
    testcases = (int)next_int(2, 4);
    vars[t_var].last_val = testcases;
  }

  // Split into lines
  vector<string> lines;
  stringstream lss(code);
  string line;
  while (getline(lss, line)) lines.push_back(line);

  auto parse_stream_vars = [](const string& stmt) -> vector<string> {
    vector<string> res;
    smatch sm;
    if (!regex_search(stmt, sm, regex(R"(\b(fin|cin)\b)"))) return res;
    string sub = stmt.substr(sm.position() + sm.length());
    regex chain_re(R"(>>\s*([a-zA-Z_][a-zA-Z0-9_]*))");
    for (auto it = sregex_iterator(sub.begin(), sub.end(), chain_re); it != sregex_iterator(); ++it) {
      res.push_back((*it)[1].str());
    }
    return res;
  };

  // 4. Detect 1D and 2D loops containing stream extraction
  struct LoopBlock {
    bool is_2d = false;
    string bound1;
    string bound2;
    vector<string> read_vars;
  };

  set<size_t> consumed_lines;
  map<size_t, LoopBlock> loop_blocks;
  regex for_re(R"(for\s*\([^;]*;\s*[a-zA-Z_][a-zA-Z0-9_]*\s*<=?\s*([a-zA-Z_][a-zA-Z0-9_]*)\s*;)");

  for (size_t i = 0; i < lines.size(); i++) {
    if (consumed_lines.count(i)) continue;
    smatch fm1;
    if (regex_search(lines[i], fm1, for_re)) {
      string b1 = fm1[1].str();
      bool found_nested = false;

      // Check if the next line is a nested `for` loop (2D matrix)
      if (i + 1 < lines.size()) {
        smatch fm2;
        if (regex_search(lines[i + 1], fm2, for_re)) {
          string b2 = fm2[1].str();
          for (size_t j = i + 1; j < min(lines.size(), i + 5); j++) {
            auto rvars = parse_stream_vars(lines[j]);
            if (!rvars.empty()) {
              loop_blocks[i] = {true, b1, b2, rvars};
              consumed_lines.insert(i + 1);
              consumed_lines.insert(j);
              found_nested = true;
              break;
            }
          }
        }
      }

      // Otherwise check for a 1D loop read
      if (!found_nested) {
        for (size_t j = i; j < min(lines.size(), i + 4); j++) {
          auto rvars = parse_stream_vars(lines[j]);
          if (!rvars.empty()) {
            loop_blocks[i] = {false, b1, "", rvars};
            consumed_lines.insert(j);
            break;
          }
        }
      }
    }
  }

  // 5. Generate matching input into files/input.in
  bool printed_t = false;
  for (int tc = 0; tc < testcases; tc++) {
    for (size_t i = 0; i < lines.size(); i++) {
      if (loop_blocks.count(i)) {
        auto blk = loop_blocks[i];
        long long rows = (vars.count(blk.bound1) && vars[blk.bound1].last_val > 0) ? vars[blk.bound1].last_val : 5;

        if (blk.is_2d) {
          long long cols = (vars.count(blk.bound2) && vars[blk.bound2].last_val > 0) ? vars[blk.bound2].last_val : 5;
          for (long long r = 0; r < rows; r++) {
            for (long long c = 0; c < cols; c++) {
              fout << gen_value(blk.read_vars[0], false) << (c + 1 == cols ? "" : " ");
            }
            fout << "\n";
          }
        } else {
          // If reading pairs like `fin >> u >> v;` inside a loop of size `m`, bound values to `n`
          long long max_v = 100;
          if (blk.read_vars.size() >= 2 && vars.count("n") && vars["n"].last_val > 0) {
            max_v = vars["n"].last_val;
          }
          for (long long k = 0; k < rows; k++) {
            for (size_t v = 0; v < blk.read_vars.size(); v++) {
              fout << gen_value(blk.read_vars[v], false, max_v);
              if (v + 1 < blk.read_vars.size()) fout << " ";
            }
            fout << (blk.read_vars.size() > 1 ? "\n" : (k + 1 == rows ? "\n" : " "));
          }
        }
        continue;
      }

      if (consumed_lines.count(i)) continue;

      auto rvars = parse_stream_vars(lines[i]);
      if (rvars.empty()) continue;

      // Print `t` once at the top if `while (t--)` was detected
      if (!t_var.empty() && rvars.size() == 1 && rvars[0] == t_var) {
        if (!printed_t) {
          fout << testcases << "\n";
          printed_t = true;
        }
        continue;
      }

      for (size_t v = 0; v < rvars.size(); v++) {
        string vn = rvars[v];
        bool likely_size = (vn == "n" || vn == "m" || vn == "k" || vn == "q" || vn == "r" || vn == "c");
        fout << gen_value(vn, likely_size) << (v + 1 == rvars.size() ? "\n" : " ");
      }
    }
  }

  return 0;
}

