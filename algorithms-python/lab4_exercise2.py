class Node:
    def __init__(self, char, freq):
        self.char = char
        self.freq = freq
        self.left = None
        self.right = None

class MinHeap:
    def __init__(self):
        self.heap = []
        
    def parent(self, i):
        return (i - 1) // 2
        
    def left_child(self, i):
        return 2 * i + 1
        
    def right_child(self, i):
        return 2 * i + 2
        
    def swap(self, i, j):
        self.heap[i], self.heap[j] = self.heap[j], self.heap[i]
        
    def insert(self, node):
        self.heap.append(node)
        i = len(self.heap) - 1
        while i != 0 and self.heap[self.parent(i)].freq > self.heap[i].freq:
            self.swap(i, self.parent(i))
            i = self.parent(i)
            
    def min_heapify(self, i):
        l = self.left_child(i)
        r = self.right_child(i)
        smallest = i
        
        if l < len(self.heap) and self.heap[l].freq < self.heap[smallest].freq:
            smallest = l
        if r < len(self.heap) and self.heap[r].freq < self.heap[smallest].freq:
            smallest = r
            
        if smallest != i:
            self.swap(i, smallest)
            self.min_heapify(smallest)
            
    def extract_min(self):
        if len(self.heap) == 0:
            return None
        if len(self.heap) == 1:
            return self.heap.pop()
            
        root = self.heap[0]
        self.heap[0] = self.heap.pop()
        self.min_heapify(0)
        
        return root
        
    def get_size(self):
        return len(self.heap)

class PriorityQueue:
    def __init__(self):
        self.min_heap = MinHeap()
        
    def push(self, node):
        self.min_heap.insert(node)
        
    def pop(self):
        return self.min_heap.extract_min()
        
    def size(self):
        return self.min_heap.get_size()

def build_huffman_tree(text):
    freq_dict = {}
    for char in text:
        if char in freq_dict:
            freq_dict[char] += 1
        else:
            freq_dict[char] = 1
            
    pq = PriorityQueue()
    for char, freq in freq_dict.items():
        pq.push(Node(char, freq))
        
    while pq.size() > 1:
        left = pq.pop()
        right = pq.pop()
        
        merged = Node(None, left.freq + right.freq)
        merged.left = left
        merged.right = right
        
        pq.push(merged)
        
    return pq.pop()

def generate_codes(node, current_code, codes):
    if node is None:
        return
        
    if node.char is not None:
        codes[node.char] = current_code
        return
        
    generate_codes(node.left, current_code + "0", codes)
    generate_codes(node.right, current_code + "1", codes)

def huffman_encoding(text):
    if len(text) == 0:
        return "", {}
        
    root = build_huffman_tree(text)
    codes = {}
    generate_codes(root, "", codes)
    
    encoded_text = ""
    for char in text:
        encoded_text += codes[char]
        
    return encoded_text, codes

def calculate_compression_ratio(text, encoded_text):
    # Assuming standard ASCII string uses 8 bits per character
    original_bits = len(text) * 8
    encoded_bits = len(encoded_text)
    return original_bits / encoded_bits if encoded_bits > 0 else 0

if __name__ == "__main__":
    expression = "I love data structures"
    print(f"Original expression: '{expression}'")
    
    encoded_text, codes = huffman_encoding(expression)
    
    print("\nHuffman Codes:")
    for char, code in sorted(codes.items()):
        print(f"'{char}': {code}")
        
    print("\nEncoded expression:")
    print(encoded_text)
    
    ratio = calculate_compression_ratio(expression, encoded_text)
    print(f"\nCompression ratio (original bits / encoded bits): {ratio:.2f}")
