# OOP Lab06 - Click the Bubble

本專案的作業內容是依照 Lab06「Click the Bubble」要求實作，但目前使用的raylib環境並不是直接從課堂指定的 template 下載而來：
https://github.com/oopnccucs/raylib-dev-template.git
本專案是使用我自己下載與設定的raylib環境完成，因此在CMake設定、raylib版本、資料夾內容或編譯細節上，可能和課堂指定的 `raylib-dev-template` 存在些微差異

主要程式碼仍放在 `src/`，類別宣告放在 `include/`，並盡量維持和課堂 template 相近的專案結構。
不過若助教或其他使用者要在不同電腦上編譯，實際需要執行的指令可能會依照本機 raylib / CMake / compiler 安裝狀況而有所不同

## 作業內容

- Bubble 會持續生成
- 可以用滑鼠點掉 Bubble
- 點掉 Bubble 後分數會增加
- 使用 `Bubble` class 封裝 Bubble 的位置、大小、顏色、分數、狀態與點擊判定
- 額外加入隨機位置、多顆 Bubble、倒數計時、Game Over 與重新開始功能

## 編譯與執行

在我目前的本機環境中，可以在專案根目錄執行：

```powershell
cmake -B build
cmake --build build
.\build\OOP_Raylib_Lab.exe
```
