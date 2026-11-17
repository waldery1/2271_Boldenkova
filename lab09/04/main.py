lst = ['hello', 'hell', 'bye', 'world', 'babye']
lst.sort(key=lambda x: (len(x), x))
print(lst)
