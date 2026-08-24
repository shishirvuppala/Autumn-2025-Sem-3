import os
import random
import subprocess


from pyeda.inter import *

def random_formula(vars, depth=3):
    """Generate a random Boolean formula with given variables and depth."""
    if len(vars) == 0:
      return True
    if depth == 0 or (len(vars) == 1 and random.random() < 0.5):
        # Base case: pick a random literal
        v = random.choice(vars)
        return v if random.random() < 0.5 else ~v
    
    op = random.choice(['and', 'or'])
    n = random.randint(2, 3)  # number of operands
    
    parts = [random_formula(vars, depth-1) for _ in range(n)]
    
    if op == 'and':
        return And(*parts)
    else:
        return Or(*parts)
      
def dump_an_example():
  nvars = random.randint(17, 20)
  X = exprvars('x', nvars)
  f = random_formula(X,5)
  # f = expr("a | b | c | d | e")
  f = expr2bdd(f)
  idx = 0
  for node in f.dfs_postorder():
    if node.root >= 0:
      idx += 1
  print(idx)
  idx = 1
  m = {}
  for node in f.dfs_postorder():
    if node.root >= 0:
      print(idx, "x"+str(node.root), m[node.lo],m[node.hi])
    if node.root == -1:
      m[node] = -1
    elif node.root == -2:
      m[node] = 0
    else:
      m[node] = idx
      idx += 1

# dump_an_example()

def many_paths_test():
  m=200
  print(m-1)
  print(1,"x1",0,-1)
  for i in range(2,m):
    print(i,f"x{i}",i-1,i-1)

def many_variable_test():
  m=200
  print(m-1)
  print(1,"x1",0,-1)
  for i in range(2,m):
    print(i,f"x{i}",i-1,-1)

many_variable_test()
