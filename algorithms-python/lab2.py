import numpy as np
from PIL import Image
import time


def get_image(name):
    img = Image.open(name).convert('RGB')
    return np.array(img)

#makes sure its correct format and saves
def save_image(img_array, name):
    Image.fromarray(img_array.astype(np.uint8)).save(name) #8bitunsigned - whole value between 0 and 255


def make_gray(img):
    # standard rgb to gray math
    gray = 0.299 * img[:, :, 0] + 0.587 * img[:, :, 1] + 0.114 * img[:, :, 2]
    return gray.astype(np.uint8) #0-255


def thresh1(gray, t):
    out = np.zeros_like(gray) #new array same size as grayscale but all 0 (black)
    out[gray >= t] = 255 #white
    return out


def thresh2(gray, t1, t2):
    out = np.zeros_like(gray)
    out[(gray >= t1) & (gray <= t2)] = 255
    return out


def equalize(gray):
    # count pixels
    hist = np.zeros(256, dtype=int) # new array(list) filled only zeros
    for val in gray.flatten(): #flatten - 2D into 1D pre built
        hist[val] += 1
    # cumulative sum
    cdf = np.zeros(256, dtype=int)
    cdf[0] = hist[0]
    for i in range(1, 256): #loops throught the shades
        cdf[i] = cdf[i - 1] + hist[i] #adds previous sum to current

    #min value
    cdf_min = cdf[cdf > 0][0] #when no pixels of some shade found skip go to next
    total_pixels = gray.size

    # map old pixels to new pixels
    lut = np.zeros(256, dtype=np.uint8)
    #Instead of doing heavy math on many pixels individually,
    # we pre-calculate the new color for all 256 possible shades just once.
    for i in range(256):
        lut[i] = round(((cdf[i] - cdf_min) / (total_pixels - cdf_min)) * 255)

    return lut[gray]


def naive_mean(gray, k=71):
    pad = k // 2
    padded = np.pad(gray, pad, mode='edge') #border same grayscale neigbour
    h, w = gray.shape #extracts hight , width from grayscaleimage
    out = np.zeros_like(gray) #for blurred output , starts black

    for i in range(h):
        for j in range(w):
            box = padded[i:i + k, j:j + k]#box goes throught padded
            out[i, j] = np.sum(box) // (k * k) #average of box
    #O(N⋅K*K)
    return out

#O(N)
#neighbours
def get_sat(gray):
    h, w = gray.shape
    sat = np.zeros((h + 1, w + 1), dtype=np.int64)

    for i in range(1, h + 1):
        for j in range(1, w + 1):
            sat[i, j] = int(gray[i - 1, j - 1]) + sat[i - 1, j] + sat[i, j - 1] - sat[i - 1, j - 1]

    return sat

#
def sat_mean(gray, k=71):
    pad = k // 2
    padded = np.pad(gray, pad, mode='edge')
    sat = get_sat(padded)

    h, w = gray.shape
    out = np.zeros_like(gray)
    area = k * k

    for i in range(h):
        for j in range(w):
            # fast sum using the table corners
            total = sat[i + k, j + k] - sat[i, j + k] - sat[i + k, j] + sat[i, j]
            out[i, j] = total // area

    return out



print("starting yoda")
yoda = get_image("yoda.jpg")
yoda_g = make_gray(yoda)

out1 = thresh1(yoda_g, 128)
save_image(out1, "yoda_single.jpg")

out2 = thresh2(yoda_g, 90, 170)
save_image(out2, "yoda_double.jpg")

yoda_eq = equalize(yoda_g)
save_image(yoda_eq, "yoda_equalized.jpg")
print("yoda is done")

print("\nloading road image")
road = get_image("road.jpg")
road_g = make_gray(road)

print("running naive filter (this will take a while)")
start1 = time.time()
res1 = naive_mean(road_g, 71)
end1 = time.time()
save_image(res1, "road_naive.jpg")

print("running sat filter")
start2 = time.time()
res2 = sat_mean(road_g, 71)
end2 = time.time()
save_image(res2, "road_sat.jpg")

print("\ntimes:")
print("naive method:", end1 - start1, "seconds")
print("sat method:", end2 - start2, "seconds")