def left_shift(row):
    first_number = row.pop(0)
    row.append(first_number)

def right_shift(row):
    last_number = row.pop()
    row.insert(0, last_number)

def is_same(mat1, mat2):
    for i in range(len(mat1)):
        if mat1[i] != mat2[i]:
            return False
    
    return True

                
def areSimilar(mat, k):    
    h = len(mat)
    mat_copy = mat.copy()

    for _ in range(k):
        for i in range(h):
            if i % 2 == 0:
                left_shift(mat_copy[i])
            else:
                right_shift(mat_copy[i])


    print(mat_copy)
    return is_same(mat, mat_copy)


l = [[1,2,1,2],[5,5,5,5],[6,3,6,3]]
areSimilar(l, 4)