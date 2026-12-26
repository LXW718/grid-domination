import Geometry

namespace Grid.LocalCheck

-- Site indices are zero based, with y varying fastest.
def site (p : Point) : Nat := 26 * (p.1 - 1) + (p.2 - 1)
def point (i : Nat) : Point := (i / 26 + 1, i % 26 + 1)
def ids := List.range 676

def mask (s : List Nat) : Nat :=
  s.foldl (fun m i => m ||| (1 <<< i)) 0

abbrev Lines := Array (Array Nat)

def table : Lines :=
  let pts := (ids.map point).toArray
  (ids.map fun q =>
    (ids.map fun x =>
      if q == x then 0 else
      ids.foldl (fun acc r =>
        if col pts[q]! pts[x]! pts[r]! then acc ||| (1 <<< r) else acc) (0 : Nat)
    ).toArray
  ).toArray

def cores : Nat → List Nat → List (List Nat)
  | 0, xs => [xs]
  | _ + 1, [] => []
  | d + 1, x :: xs =>
    cores d xs ++ (cores (d+1) xs).map (fun ys => x :: ys)

structure Row where
  singles : Nat
  rays : Array Nat

-- For fixed x,y, intersect all constraints on the last site z.
def blocked (x y : Nat) : List Row → Nat → Bool
  | [], allowed => allowed == 0
  | r :: rs, allowed =>
    if r.singles.testBit x || r.singles.testBit y || r.rays[x]!.testBit y then
      blocked x y rs allowed
    else
      let nextMask := allowed &&& (r.singles ||| r.rays[x]! ||| r.rays[y]!)
      nextMask == 0 || blocked x y rs nextMask

def testCore (lines : Lines) (c : List Nat) : Bool :=
  let taken := c.foldl (fun a i =>
    c.foldl (fun b j => b ||| lines[i]![j]!) a) (0 : Nat)
  let holes := ids.filter fun i => !(taken.testBit i)
  let choices := mask holes
  let rows : List Row := holes.map fun q =>
    let rays := lines[q]!
    let singles := c.foldl (fun m i => m ||| rays[i]!) (0 : Nat)
    { singles := singles, rays := rays }
  decide (c.length = 18 ∧ 22 ≤ holes.length ∧ holes.length ≤ 143) &&
    holes.all fun x => holes.all fun y =>
      decide (x ≥ y) || blocked x y rows (choices - (1 <<< x) - (1 <<< y))

def run (s : List Point) : Bool :=
  let cs := cores 4 (s.map site)
  cs.length == 7315 && cs.all (testCore table)

end Grid.LocalCheck
