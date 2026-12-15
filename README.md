# KeyFix

מתקן הקלדה חכם ל-Windows. מזהה כשמקלידים עברית במקלדת אנגלית (או להפך) ומציע תיקון בלחיצת מקש.

## בנייה

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

## שימוש

1. הרץ את `KeyFix.exe`
2. האייקון יופיע ב-System Tray
3. הקלד כרגיל - כשתסיים מילה שגויה, תופיע בועה
4. לחץ Tab כדי לתקן

## הגדרות

לחץ פעמיים על האייקון ב-Tray.

## רישיון

MIT
