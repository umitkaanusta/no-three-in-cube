import Std

namespace FullPlanes

-- Cell i has coordinates (i / n, i % n). Bit i in a mask records membership.
def encode : List Nat → Nat
  | [] => 0
  | i::l => 2^i ||| encode l

def safe (n i j k : Nat) : Bool :=
  i == k || j == k || i == j ||
    (i/n)*(j%n) + (j/n)*(k%n) + (k/n)*(i%n) !=
    (j/n)*(i%n) + (k/n)*(j%n) + (i/n)*(k%n)

def tab (n : Nat) (f : Nat → Nat → Nat) : Array (Array Nat) :=
  ((List.range (n*n)).map fun i => ((List.range (n*n)).map (f i)).toArray).toArray

def lines (n : Nat) := tab n fun i j =>
  encode ((List.range (n*n)).filter (safe n i j))

def at2 (t : Array (Array Nat)) (i j : Nat) := ((t[i]?).getD #[])[j]?.getD 0

def prune (t : Array (Array Nat)) (i : Nat) (chosen : List Nat) (free : Nat) : Nat :=
  chosen.foldl (fun m j => m &&& at2 t i j) free

def rows (n : Nat) := (List.range n).map fun y => (List.range n).map (fun z => y*n+z)

def viable (free : Nat) : List Nat → Bool
  | [] => false
  | i::r => if free.testBit i then r.any free.testBit else viable free r

def branches (parallel : Bool) (l : List Nat) (f : Nat → List (List Nat)) :=
  if parallel then
    ((l.map (fun i => Task.spawn fun _ => f i)).map Task.get).flatten
  else l.flatMap f

theorem branches_eq (p : Bool) (l : List Nat) (f : Nat → List (List Nat)) :
    branches p l f = l.flatMap f := by
  cases p
  · rfl
  · simp only [branches, if_true, List.map_map, List.flatMap_def]; rfl

def search (t : Array (Array Nat)) (chosen : List Nat) (free : Nat) :
    List (List Nat) → List (List Nat)
  | [] => [chosen]
  | r :: rs =>
    if rs.all (viable free) then
      let allowed := r.filter free.testBit
      branches chosen.isEmpty allowed fun i =>
        let m := prune t i chosen free
        if rs.all (viable m) then
          branches chosen.isEmpty (allowed.filter (fun j => i < j && m.testBit j)) fun j =>
            search t (i::j::chosen) (prune t j (i::chosen) m) rs
        else []
    else []

def catalog (n : Nat) := search (lines n) [] (2^(n*n)-1) (rows n)

def mid (n i j : Nat) : Nat :=
  if (i/n+j/n)%2 == 0 && (i%n+j%n)%2 == 0 then 2^((i+j)/2) else 0

def unionOf (l : List Nat) (f : Nat → Nat) : Nat :=
  l.foldl (fun m i => m ||| f i) 0

def shadow (t : Array (Array Nat)) (a c : List Nat) : Nat :=
  unionOf a fun i => unionOf c (at2 t i)

def noAP (n : Nat) : Bool :=
  let bs := catalog n
  let ms := bs.map encode
  let t := tab n (mid n)
  bs.all fun a => bs.all fun c =>
    let m := shadow t a c
    ms.all fun b => m &&& b != 0


abbrev Triple := List Nat × List Nat × List Nat

def compatible (n : Nat) (bs : List (List Nat)) : List Triple :=
  let t := tab n (mid n)
  let masks := bs.map fun b => (encode b,b)
  bs.flatMap fun a => bs.flatMap fun c =>
    let m := shadow t a c
    ((masks.filter fun b => m &&& b.1 == 0).map fun b => (a,b.2,c))

def chainFree (n : Nat) : Bool :=
  let ts := compatible n (catalog n)
  ts.all fun t => ts.all fun u => t.2.1 != u.1 || t.2.2 != u.2.1

end FullPlanes
