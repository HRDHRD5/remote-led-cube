# Schleifen und Verzweigungen

Um die Redundanz zu vermeiden, denselben Code immer wieder zu schreiben, gibt es Schleifen und Verzweigungen. In Python wird ein Abschnitt, der Teil einer Schleife oder einer Verzweigung ist, durch die `Tab`-Taste auf der Tastatur nach rechts eingerückt.

Eine Schleife hat immer eine Bedingung, die einen Booleschen Wert (Wahrheitswert) enthält. Solange dieser Wert `True` ist, beginnt die Schleife wieder von vorne, sobald sie das Ende ihres Inhalts erreicht hat.

```python
# Diese Schleife läuft unendlich lange
while True:
    print("Test")

# Diese Schleife läuft 10 Mal:
x = 0
while x < 10:
    print(x)
    x = x + 1

# Dies ist eine spezialisierte Schleife, die 10 Mal iteriert:
for x in range(10):
    print(x)

```

Verzweigungen ermöglichen Entscheidungen basierend auf Variablenwerten. Ihr Inhalt wird nur ausgeführt, wenn die Bedingung der `if`-Anweisung `True` ist. Am Ende einer `if`-Anweisung kann ein `else` platziert werden. Dieses wird ausgeführt, wenn die vorherige Bedingung `False` ist.

```python
# Gib gerade oder ungerade von 0 bis 10 aus
for i in range(10):
    if i % 2 == 0:
        print("gerade")
    else:
        print("ungerade")

```

# 2-a - Sich bewegender Pixel

Lass einen Pixel in einer geraden Linie wandern. Starte bei Koordinaten deiner Wahl. Wenn der Pixel den Rand des Würfels erreicht, lass ihn am Ende des Würfels wieder erscheinen.

> ***HINWEIS*:** Der Modulo-Operator berechnet den Rest einer Division. So liefert `x % 10` immer die letzte Ziffer der Zahl im Zehnersystem.

# 2-b - Hin- und herspringender Pixel

Lass einen Pixel von einem Rand zur gegenüberliegenden Seite wandern. Wenn er den Rand auf der anderen Seite erreicht, lass ihn umdrehen und zurückkommen. Wenn er an der Startposition angelangt ist, fange wieder von vorne an.

# 2-c - Oben und unten

Lass den Pixel von einer unteren Ecke diagonal nach oben zu einer anderen Ecke wandern. Wenn diese Ecke erreicht ist, lass den Pixel umspringen (er fährt in der oberen Ecke direkt über dem Start fort) und lass ihn von dort aus diagonal nach unten wandern.

# 2-d - Pixel-Zittern

Starte bei Koordinaten deiner Wahl. Lass deinen Pixel bei jedem Schritt in eine zufällige Richtung wandern. Füge danach so viele Pixel hinzu, wie du möchtest (zum Beispiel 20), und lass sie alle in jedem Frame in zufällige Richtungen wandern.

> ***HINWEIS*:** In Python erhältst du eine Zufallszahl mit der Funktion `random.randint(min, max)`. Diese Funktion liefert dir eine Zufallszahl zwischen `min` und `max` (einschließlich).

Probiere diese Animation auf dem echten Würfel aus!