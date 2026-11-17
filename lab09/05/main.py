# Ввод: hello   ,   world ,   and ,   goodbye
# Вывод: 5, 5, 3, 7 (или аналогичный через map)
print(*map(len, map(str.strip, input().split(','))), sep=', ')
