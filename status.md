# 專案狀態 (Status)

> 更新：2026-12-19。依據 git 歷史、GitHub PR 記錄與實際 build/test 驗證。

## 分支現況

| 分支 | 狀態 |
|---|---|
| `main` | 已發到 PR #5（readme 1.0.2），= `origin/main` |
| **`feat/pda-func`（目前分支）** | **領先 `origin/main` 3 個 commit，尚未 PR / 未合併** |
| `chore/readme`、`refactor/reader`、`hotfix/cjk_fonts` | 已完全合併進 main，過時可刪 |

`feat/pda-func` 領先的內容（13 檔案、+913/−353）：Invoice App、Marquee App、省電最佳化。

## ✅ 已完成

### 系統核心
- 狀態列（時間/日期/電量/電壓/Wi-Fi）、通知系統、檔案選擇器
- 低功耗管理：60 秒無操作休眠、低電量 15 秒、電壓閾值強制關機
- Wi-Fi + NTP 校時（SD 卡 `config.json`）、觸控校正存 `/calibration.json`
- SD 卡支援 + `sdMounted` 安全檢查、SHT30 感測器 + 每 30 分鐘 CSV 記錄（含 5000 筆自動清理）

### Apps（全部已註冊於 `main.cpp`）
- **Launcher**：滾動選單 + 撥輪操作
- **Reader**：txt 瀏覽、**CJK 支援**（PR #3）、斷點續讀（`lastReadLine` 存於 app config）、檔案瀏覽器、pre-render 行緩衝
- **Environment**：溫濕度、舒適度表情、歷史折線圖 + 游標
- **Settings**：手動校時、觸控校正
- **Test**：觸控/撥輪硬體測試
- **Invoice**：載具條碼（feat/pda-func）
- **Marquee**：跑馬燈（feat/pda-func，未進 main）

### 修正史（已合併 PR）
- #1 Reader 重構、#2 README+LICENSE、#3 CJK 字型、#4 移除不完整的 remember-paging、#5 README 1.0.2
- `bc1c3eb` 省電最佳化

### 開發環境（2026-12-19 驗證）
- ✅ `pio run` → SUCCESS（RAM 1.2%、Flash 65.3%）
- ✅ `pio test -e m5stack_paper --without-uploading --without-testing` → PASSED
- 修復 `penv` Python 依賴損壞（`pip install -U platformio==6.1.18`）
- 新增 `AGENTS.md`（給 Coding Agent 的指令/架構/坑）
- 新增 `test/test_core/` Unity 測試骨架（setup() 入口，規避 ESP32 core 3.x link 坑）

## ⏳ 待完成

1. **`feat/pda-func` 尚未合併**：需開 PR → main（Invoice + Marquee + 省電）。這是最大的未闭合項。
2. **未 commit 的檔案**：`AGENTS.md`、`test/test_core/`（目前 untracked）。
3. ~~README 缺 Marquee 介紹~~、~~授權不一致~~：已修（2026-12-19）— README 補上 Marquee 章節、授權改為 GPL-3.0（與 LICENSE 檔一致）。
5. **測試僅 smoke 層級**：只測常數/預設值；App 邏輯綁死 `sys` 與硬體，尚無可脱离 ESP32 的單元測試。板上實際跑 `pio test` 也尚未驗證過（需要接 M5Paper）。
6. **無 CI**：目前没有任何自動 build/test 流水線（建 GitHub Actions 跑 `pio run` + test 編譯是最便宜的起点）。
7. 過時本地分支 3 個（見上表）可清。

## 快速驗證指令

```bash
pio run                                                        # build
pio test -e m5stack_paper --without-uploading --without-testing # test 編譯（免硬體）
pio test -e m5stack_paper                                      # 板上跑測試（需接板）
```
