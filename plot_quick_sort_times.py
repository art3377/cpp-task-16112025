import matplotlib.pyplot as plt
import csv

sizes, random_times, reverse_times, sorted_times = [], [], [], []

with open('quick_sort_times.csv', newline='') as csvfile:
    reader = csv.DictReader(csvfile)
    for row in reader:
        sizes.append(int(row['size']))
        random_times.append(float(row['random']))
        reverse_times.append(float(row['sorted']))
        sorted_times.append(float(row['worst_case']))

plt.plot(sizes, random_times, marker='o', label='Random arrays')
plt.plot(sizes, reverse_times, marker='o', label='Sorted arrays')
plt.plot(sizes, sorted_times, marker='o', label='Worst case arrays')
plt.xlabel('Array size (number of elements)')
plt.ylabel('Time (ms)')
plt.title('Quik Sort Execution Time')
plt.legend()
plt.grid(True)
plt.show()