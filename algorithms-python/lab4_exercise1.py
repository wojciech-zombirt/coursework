import os
import sys
import time

def levenshtein_distance(s1, s2):
    m, n = len(s1), len(s2)
    dp = [[0] * (n + 1) for _ in range(m + 1)] #grid 0
    for i in range(m + 1):
        dp[i][0] = i
    for j in range(n + 1):
        dp[0][j] = j

    for i in range(1, m + 1):
        for j in range(1, n + 1):
            if s1[i-1] == s2[j-1]: #match
                cost = 0
            else:
                cost = 1
            dp[i][j] = min(dp[i-1][j] + 1,      # deletion
                           dp[i][j-1] + 1,      # insertion
                           dp[i-1][j-1] + cost) # substitution
    return dp[m][n]

def hamming_distance(s1, s2):
    distance = abs(len(s1) - len(s2))
    for c1, c2 in zip(s1, s2):
        if c1 != c2:
            distance += 1
    return distance

def indel_distance(s1, s2):
    m, n = len(s1), len(s2)
    dp = [[0] * (n + 1) for _ in range(m + 1)]
    for i in range(m + 1):
        dp[i][0] = i
    for j in range(n + 1):
        dp[0][j] = j
        
    for i in range(1, m + 1):
        for j in range(1, n + 1):
            if s1[i-1] == s2[j-1]:
                dp[i][j] = dp[i-1][j-1]
            else:
                dp[i][j] = min(dp[i-1][j] + 1, dp[i][j-1] + 1) #delete, instert
    return dp[m][n]


adjacent_keys = {
    'q': 'wa', 'w': 'qeas', 'e': 'wrsd', 'r': 'etdf', 't': 'ryfg', 'y': 'tugh', 'u': 'yihj', 'i': 'uojk', 'o': 'ipkl', 'p': 'ol',
    'a': 'qwsz', 's': 'awedxz', 'd': 'serfcx', 'f': 'drtgvc', 'g': 'ftyhbv', 'h': 'gyujnb', 'j': 'huikmn', 'k': 'jiolm', 'l': 'kop',
    'z': 'asx', 'x': 'zsdc', 'c': 'xdfv', 'v': 'cfgb', 'b': 'vghn', 'n': 'bhjm', 'm': 'njk'
}

def substitution_cost(c1, c2):
    if c1 == c2:
        return 0
    # Make typing errors like 'o' and 'p' cheaper
    if c1 in adjacent_keys and c2 in adjacent_keys[c1]:
        return 0.5
    if c2 in adjacent_keys and c1 in adjacent_keys[c2]:
        return 0.5
    return 1

def modified_levenshtein(s1, s2):
    m, n = len(s1), len(s2)
    dp = [[0] * (n + 1) for _ in range(m + 1)]
    for i in range(m + 1):
        dp[i][0] = i
    for j in range(n + 1):
        dp[0][j] = j
        
    for i in range(1, m + 1):
        for j in range(1, n + 1):
            cost = substitution_cost(s1[i-1], s2[j-1])
            dp[i][j] = min(dp[i-1][j] + 1, 
                           dp[i][j-1] + 1, 
                           dp[i-1][j-1] + cost)
    return dp[m][n]

def modified_hamming(s1, s2):
    distance = abs(len(s1) - len(s2))
    for c1, c2 in zip(s1, s2):
        if c1 != c2:
            distance += substitution_cost(c1, c2)
    return distance


def load_words(filename):
    with open(filename, 'r') as f:
        words = f.read().splitlines()
    return set(word.lower() for word in words)

def char_histogram(word):
    hist = [0] * 26
    for c in word:
        if 'a' <= c <= 'z':
            hist[ord(c) - ord('a')] += 1
    return hist

def histogram_distance(h1, h2):
    return sum(abs(a - b) for a, b in zip(h1, h2))

def precompute_histograms(words):#once at boot
    words_histograms = []
    for word in words:
        words_histograms.append((word, len(word), char_histogram(word)))
    return words_histograms

def suggest_word(word, words_histograms, word_set):
    if word in word_set:
        #if exist no return, no correction
        return word

    w_len = len(word)
    w_hist = char_histogram(word)

    best_word = word
    min_dist = float('inf')

    for cand, c_len, c_hist in words_histograms:
        # Filter out words that are too different in length
        if abs(c_len - w_len) > 2:
            continue

        # Filter out words that have very different character frequencies
        if histogram_distance(w_hist, c_hist) > 4:
            continue
            
        dist = modified_levenshtein(word, cand)
        
        if dist < min_dist:
            min_dist = dist
            best_word = cand
            if min_dist <= 0.5:
                break
                
    return best_word

def spell_check_file(input_file, output_file, words_histograms, word_set):
    with open(input_file, 'r') as f:
        text = f.read().lower()
        
    # keep only letters and spaces
    clean_text = ""
    for char in text:
        if char.isalpha() or char.isspace():
            clean_text += char
            
    words_in_text = clean_text.split()
    corrected_words = []
    
    print(f"Checking {len(words_in_text)} words", end="")
    for w in words_in_text:
        corrected_w = suggest_word(w, words_histograms, word_set)
        corrected_words.append(corrected_w)
        print(".", end="", flush=True)
    print()
            
    with open(output_file, 'w') as f:
        f.write(' '.join(corrected_words))

if __name__ == "__main__":
    db_file = "words_alpha (1).txt"
    if not os.path.exists(db_file):
        db_file = "words_alpha.txt"
        
    print("Loading dictionary...")
    word_set = load_words(db_file)
    print(f"Loaded {len(word_set)} words.")
    
    print("Precomputing word histograms")
    words_histograms = precompute_histograms(word_set)
    
    input_filename = "input.txt"
    output_filename = "output.txt"
    
    if len(sys.argv) == 3:
        input_filename = sys.argv[1]
        output_filename = sys.argv[2]
    
    if not os.path.exists(input_filename): #creates file if missing
        with open(input_filename, "w") as f:
            f.write("helpo wprld thos is a test of tge spell checker")
            
    print(f"Running spellcheck on '{input_filename}'")
    start = time.time()
    
    spell_check_file(input_filename, output_filename, words_histograms, word_set)
    
    print(f" Results saved to '{output_filename}'")
    print(f"Execution time: {round(time.time() - start, 2)}s")
