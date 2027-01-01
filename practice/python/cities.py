import math
import random

# 1. Create a set of cities and coordinates
city_names = ['Łódź', 'Warszawa', 'Kraków', 'Wrocław', 'Poznań', 'Gdańsk', 'Szczecin']
cities = {}

# Assign random coordinates between -100 and 100
for name in city_names:
    x = random.uniform(-100, 100)
    y = random.uniform(-100, 100)
    cities[name] = (x, y)


def get_distance(c1, c2):
    a = c1[0] - c2[0]
    b = c1[1] - c2[1]
    return math.sqrt((a ** 2) + (b ** 2))


# 1a & 2: Scenario A - 100% connected graph (Weighted graph)
graph_100 = {}
for c1 in city_names:
    graph_100[c1] = {}
    for c2 in city_names:
        if c1 != c2:
            graph_100[c1][c2] = get_distance(cities[c1], cities[c2])

# 1b & 2: Scenario B - ~80% connected graph
graph_80 = {city: {} for city in city_names}
for i in range(len(city_names)):
    for j in range(i + 1, len(city_names)): #  at i+1 zeby sie nie powtarzalo
        c1 = city_names[i]
        c2 = city_names[j]
        # 80% chance to create a road between two cities
        if random.random() < 0.80:
            dist = get_distance(cities[c1], cities[c2])
            graph_80[c1][c2] = dist
            graph_80[c2][c1] = dist  # undirected


# 3a. Full search using BFS
def tsp_bfs(graph, start):
    queue = [(start, [start], 0)]
    best_path = None
    best_cost = float('inf')
    num_cities = len(graph)

    while len(queue) > 0:
        curr, path, cost = queue.pop(0)  # BFS takes from the FRONT

        if len(path) == num_cities:
            if start in graph[curr]:  # Check if road back home exists
                total_cost = cost + graph[curr][start]
                if total_cost < best_cost:
                    best_cost = total_cost
                    best_path = path + [start]
        else:
            for neighbor in graph[curr]:
                if neighbor not in path:
                    new_cost = cost + graph[curr][neighbor]
                    queue.append((neighbor, path + [neighbor], new_cost))

    return best_path, best_cost


# 3a. Full search using DFS , stack
def tsp_dfs(graph, start):
    stack = [(start, [start], 0)]
    best_path = None
    best_cost = float('inf')
    num_cities = len(graph)

    while len(stack) > 0:
        curr, path, cost = stack.pop()  # DFS takes from the BACK (LIFO)

        if len(path) == num_cities:
            if start in graph[curr]:
                total_cost = cost + graph[curr][start]
                if total_cost < best_cost:
                    best_cost = total_cost
                    best_path = path + [start]
        else:
            for neighbor in graph[curr]:
                if neighbor not in path:
                    new_cost = cost + graph[curr][neighbor]
                    stack.append((neighbor, path + [neighbor], new_cost))

    return best_path, best_cost


# 3b. Approximate using Minimum Spanning Tree (MST - Prim's Algorithm)
def tsp_mst_approx(graph, start):
    visited = [start]
    edges = []

    # Build MST
    while len(visited) < len(graph):
        possible_edges = []
        for v in visited:
            for neighbor, cost in graph[v].items():
                if neighbor not in visited:
                    possible_edges.append((cost, v, neighbor))

        if len(possible_edges) == 0:
            return None, float('inf')  # Graph is disconnected

        # Sort and pick the cheapest edge
        possible_edges.sort()
        best_edge = possible_edges[0]
        visited.append(best_edge[2])
        edges.append(best_edge)

    # Preorder traversal approximation (following the order MST added them)
    path = visited

    # Calculate final cost and add return home
    total_cost = 0
    for i in range(len(path) - 1):
        c1 = path[i]
        c2 = path[i + 1]
        if c2 in graph[c1]:
            total_cost += graph[c1][c2]
        else:
            return None, float('inf')

    if start in graph[path[-1]]:
        path.append(start)
        total_cost += graph[path[-2]][start]
        return path, total_cost

    return None, float('inf')


# 3c. Approximate using Greedy Search (Nearest Neighbor)
def tsp_greedy(graph, start):
    path = [start]
    curr = start
    total_cost = 0

    while len(path) < len(graph):
        best_next = None
        best_dist = float('inf')

        # Look for the closest unvisited city
        for neighbor, dist in graph[curr].items():
            if neighbor not in path and dist < best_dist:
                best_dist = dist
                best_next = neighbor

        if best_next is None:
            return None, float('inf')  # Stuck, disconnected

        path.append(best_next)
        total_cost += best_dist
        curr = best_next

    # Return home
    if start in graph[curr]:
        path.append(start)
        total_cost += graph[curr][start]
        return path, total_cost

    return None, float('inf')


# 4. Bidirectional search for shortest path between two NOT directly connected cities
def bidirectional_search(graph, start, goal):
    # Queues store: (current_city, path_taken, total_cost)
    queue_start = [(start, [start], 0)]
    queue_goal = [(goal, [goal], 0)]

    # Dictionaries to track visited cities and costs from both sides
    visited_start = {start: (0, [start])}
    visited_goal = {goal: (0, [goal])}

    best_cost = float('inf')
    best_path = []

    while len(queue_start) > 0 and len(queue_goal) > 0:
        # Step forward from START side
        curr_s, path_s, cost_s = queue_start.pop(0)
        for neighbor, dist in graph[curr_s].items():
            new_cost = cost_s + dist
            new_path = path_s + [neighbor]

            if neighbor not in visited_start or new_cost < visited_start[neighbor][0]:
                visited_start[neighbor] = (new_cost, new_path)
                queue_start.append((neighbor, new_path, new_cost))

                # Check if sides intersect
                if neighbor in visited_goal:
                    total = new_cost + visited_goal[neighbor][0]
                    if total < best_cost:
                        best_cost = total
                        # Combine paths (reverse the goal side and remove overlapping middle node)
                        best_path = new_path + visited_goal[neighbor][1][::-1][1:]

        # Step forward from GOAL side
        curr_g, path_g, cost_g = queue_goal.pop(0)
        for neighbor, dist in graph[curr_g].items():
            new_cost = cost_g + dist
            new_path = path_g + [neighbor]

            if neighbor not in visited_goal or new_cost < visited_goal[neighbor][0]:
                visited_goal[neighbor] = (new_cost, new_path)
                queue_goal.append((neighbor, new_path, new_cost))

                # Check if sides intersect
                if neighbor in visited_start:
                    total = new_cost + visited_start[neighbor][0]
                    if total < best_cost:
                        best_cost = total
                        # Combine paths
                        best_path = visited_start[neighbor][1] + new_path[::-1][1:]

    return best_path, best_cost


# Helper: Find two disconnected cities in the 80% graph
def find_disconnected_pair(graph):
    cities = list(graph.keys())
    for i in range(len(cities)):
        for j in range(i + 1, len(cities)):
            if cities[j] not in graph[cities[i]]:
                return cities[i], cities[j]
    return None, None




print("--- 100% CONNECTED SCENARIO ---")
print("BFS:", tsp_bfs(graph_100, 'Łódź'))
print("DFS:", tsp_dfs(graph_100, 'Łódź'))
print("MST Approx:", tsp_mst_approx(graph_100, 'Łódź'))
print("Greedy:", tsp_greedy(graph_100, 'Łódź'))

print("\n--- 80% CONNECTED SCENARIO ---")
# Note: Results in 80% might be 'None' if random road generation isolated a city
print("BFS:", tsp_bfs(graph_80, 'Łódź'))
print("DFS:", tsp_dfs(graph_80, 'Łódź'))
print("MST Approx:", tsp_mst_approx(graph_80, 'Łódź'))
print("Greedy:", tsp_greedy(graph_80, 'Łódź'))

print("\n--- BIDIRECTIONAL SEARCH ---")
city1, city2 = find_disconnected_pair(graph_80)
if city1 and city2:
    print(f"Finding path between {city1} and {city2} (Not directly connected):")
    b_path, b_cost = bidirectional_search(graph_80, city1, city2)
    print("Path:", b_path)
    print("Cost:", b_cost)
else:
    print("Could not find a disconnected pair (Graph ended up too connected by random chance).")