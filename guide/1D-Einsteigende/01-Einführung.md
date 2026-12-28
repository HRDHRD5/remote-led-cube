# Ein Programm – Eine Abfolge von Anweisungen

### Einführung in Variablen

```python
# Kommentare beginnen mit einer Raute

# Um eine Variable zu erstellen, weise einem Variablennamen deiner Wahl einen Wert zu
zero = 0

# Um die Variable in der Befehlszeile anzuzeigen, kannst du die print-Funktion verwenden
print(zero)

# Text kann ebenfalls in Variablen gespeichert werden
some_text = "Hallo Welt!"

# True und False sind Schlüsselwörter, die den Wert von genau 2 möglichen Zuständen kennzeichnen (wahr oder falsch). Diese Variablen werden Booleans (kurz bool) genannt.
learning_python = True

```

> ***HINWEIS*:** In Python haben Variablen einen Datentyp basierend auf ihrem Inhalt (das nennt sich `Dynamische Typisierung`).
> Abhängig vom Datentyp variieren die für diese Variablen verfügbaren Operationen. Du kannst den Datentyp eines Wertes mit `Typumwandlungen` (Type Casts) ändern.
> Einfache Werte, die Variablen zugewiesen oder in Operationen verwendet werden können, heißen `Literale`.

> ***FUNKTIONEN*:** Funktionen kapseln viele Anweisungen, um den Zugriff auf Operationen zu erleichtern.
> Funktionen nehmen Argumente entgegen, die von den Anweisungen der Funktion verarbeitet werden können. Argumente werden in runden Klammern angegeben und durch Kommas getrennt.
> Im Fall der `print`-Funktion ist das Argument eine Variable, deren Wert auf der Befehlszeile ausgegeben werden soll.

Gängige Operationen:

```python
# Diese Operationen liefern eine Zahl als Ergebnis
a = 1 + 2  # Addition
b = 1 / 3  # Division
c = a - b  # Subtraktion
a = c * b  # Multiplikation
b = a % c  # Modulo-Operator

# Diese Vergleichsoperationen liefern einen bool-Wert als Ergebnis
test = a < b   # kleiner als
test = a >= b  # größer oder gleich
test = a == b  # Gleichheit
# In diesen Fällen ist test True, wenn die Bedingungen erfüllt sind

```

# Der Cube

In Software wird der Cube wie ein dreidimensionales Koordinatensystem behandelt. Jedes Pixel hat drei Koordinaten (X, Y, Z).

Für Computer und Programmierung ist es üblich, bei `0` zu zählen zu beginnen. Da der Cube 8x8x8 LEDs hat, können die Koordinaten X, Y, Z jeweils Werte von `0` bis `7` annehmen – `{ 0, 1, 2, 3, 4, 5, 6, 7 }`.

Der Cube zeigt immer den letzten Frame an, der eingestellt wurde. Die Python-Bibliothek verfügt über Funktionen, um die LEDs zu manipulieren und dann den Cube zu aktualisieren (den Frame an den Cube zu senden).

Die erforderlichen Funktionen sind folgende:

```python
# Schalte die LED mit den Koordinaten (x, y, z) ein, wenn 'on' True ist, oder aus, wenn es False ist
cube.set_coord(x, y, z, on)

# Schalte alle LEDs aus
cube.off()

# Sende den aktuellen Frame an den Cube
cube.update()

# Warte für die angegebene Zeit in Sekunden. Dies kann auch ein Bruchteil einer Sekunde sein, wie z.B. 0.1
cube.wait(seconds)

```

# 1-a – Blinkendes Pixel

Schalte ein Pixel deiner Wahl auf `on`, warte `0.2` Sekunden, schalte es wieder `off` und warte erneut `0.2` Sekunden. Wenn du nicht weißt, welches Pixel du wählen sollst, nimm einfach (0, 0, 0).

> ***TIPP*:** Denke daran, den Cube jedes Mal zu aktualisieren, nachdem du die LEDs in die gewünschten Zustände versetzt hast. Denke außerdem daran, alle LEDs wieder auszuschalten, wenn du einen sauberen Zustand haben möchtest.

# 1-b – Pixel in jeder Ecke

Lass alle Eck-Pixel des Cube aufleuchten. Schalte sie auf `on`, warte `0.2` Sekunden, schalte sie wieder `off` und warte erneut `0.2` Sekunden.

# 1-c – Von einer Ecke zur nächsten

Lass jedes Eck-Pixel nacheinander aufleuchten. Warte dazwischen jeweils `0.1` Sekunden.

Probiere diese Animation auf dem echten Cube aus!