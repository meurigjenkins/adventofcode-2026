
def check_square(grid, y_start, x_start, x_end):
    length = x_end - x_start
    y_end = y_start + length
    if y_end < len(grid):
        if grid[y_end][x_start] == '#' and grid[y_end][x_end] == '#':
            return 1
    return 0

def check_square_r(grid, start, end):
    x_vector = end[0] - start[0]
    y_vector = end[1] - start[1]

    if x_vector == 0:
        return 0

    initial_x = start[0]
    initial_y = start[1]

    if is_valid_position(grid, initial_x, initial_y) and grid[initial_y][initial_x] == '#':
        second_x = initial_x + x_vector
        second_y = initial_y + y_vector
        if is_valid_position(grid, second_x, second_y) and grid[second_y][second_x] == '#':
            third_x = second_x - y_vector
            third_y = second_y + x_vector
            if is_valid_position(grid, third_x, third_y) and grid[third_y][third_x] == '#':
                final_x = third_x - x_vector
                final_y = third_y - y_vector
                if is_valid_position(grid, final_x, final_y) and grid[final_y][final_x] == '#':
                    return 1
    return 0


def is_valid_position(grid, x, y):
    x_max = len(grid[0])
    y_max = len(grid)
    if 0 <= x < x_max and 0 <= y < y_max:
        return True
    return False



with open('input.txt') as f:
    grid = [line.rstrip() for line in f]

# PART 1
# ------------

square_count = 0

for y, row in enumerate(grid):
    for x_start, c in enumerate(row):
        if c != '#' or x_start == len(row) - 1:
            continue
        for x_end, ch in enumerate(row):
            if ch == '#' and x_end > x_start:
                square_count += check_square(grid,y,x_start,x_end)

print(f'Part 1: {square_count}')

# PART 2
# --------------

square_count_r = 0

for y_start, row in enumerate(grid):
    for x_start, c in enumerate(row):
        if c == '#':
            for y_end, cmp_row in enumerate(grid):
                for x_end, cmp_c in enumerate(cmp_row):
                    if x_start == x_end and y_start == y_end:
                        continue
                    if x_end < x_start or y_end < y_start:
                        continue
                    if x_end + y_end >= x_start + y_start:
                        if grid[y_end][x_end] == '#':
                            start = (x_start, y_start)
                            end = (x_end, y_end)
                            square_count_r += check_square_r(grid, start, end)


print(f'Part 2: {square_count_r}')


       
        
        
        
        
            