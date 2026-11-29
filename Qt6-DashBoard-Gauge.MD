# DialGauge

dialgauge.h

dialgauge.cpp

## Compile Error 

This compilation error **(dialgauge.h) not found**" 

### The Fix: Update Header Properties in Qt Designer

Paragraph.
1. Open your mainwindow.ui file inside Qt Creator.
2. In the right-hand panel, look at your Object Inspector tree.
3. Locate your promoted widget (the one you named DialGauge).
4. Right-click on that widget name and select Promote to... (or Promoted Widgets...).
5. In the top half of the window configuration box, you will see a list of Promoted Classes. Look at the entry for DialGauge.
6. Global include: Make sure this checkbox is UNCHECKED. When unchecked, the 
UI compiler uses "dialgauge.h" (local path) instead of <dialgauge.h> (system path)





