import Std

namespace Grid

abbrev Point := Nat × Nat

-- The two sides of the determinant, with no truncated subtraction.
def col (a b c : Point) : Bool :=
  decide (a.1 * b.2 + b.1 * c.2 + c.1 * a.2 =
          a.2 * b.1 + b.2 * c.1 + c.2 * a.1)

def inside (n : Nat) (a : Point) : Prop :=
  1 ≤ a.1 ∧ a.1 ≤ n ∧ 1 ≤ a.2 ∧ a.2 ≤ n

def independent (s : List Point) : Prop :=
  ∀ a ∈ s, ∀ b ∈ s, ∀ c ∈ s,
    a = b ∨ a = c ∨ b = c ∨ col a b c = false

def dominates (n : Nat) (s : List Point) : Prop :=
  ∀ p : Point, inside n p →
    p ∈ s ∨ ∃ a ∈ s, ∃ b ∈ s, a ≠ b ∧ col a b p = true

def certificate (n k : Nat) (s : List Point) : Prop :=
  s.length = k ∧ s.Nodup ∧ (∀ p ∈ s, inside n p) ∧
  independent s ∧ dominates n s

def upperBound (n k : Nat) : Prop :=
  ∃ s : List Point, certificate n k s

def check (n k : Nat) (s : List Point) : Bool :=
  (((decide (s.length = k) && decide s.Nodup) &&
  (s.all fun p => decide (1 ≤ p.1 ∧ p.1 ≤ n ∧ 1 ≤ p.2 ∧ p.2 ≤ n))) &&
  (s.all fun a => s.all fun b => s.all fun c =>
    decide (a = b ∨ a = c ∨ b = c ∨ col a b c = false))) &&
  ((List.range n).all fun x => (List.range n).all fun y =>
    let p := (x+1, y+1)
    decide (p ∈ s) || s.any fun a => s.any fun b =>
      decide (a ≠ b) && col a b p)

theorem sound {n k : Nat} {s : List Point} (h : check n k s = true) :
    certificate n k s := by
  simp only [check, Bool.and_eq_true, List.all_eq_true, decide_eq_true_eq,
    List.mem_range, Bool.or_eq_true, List.any_eq_true] at h
  obtain ⟨⟨⟨⟨hlen, hnd⟩, hin⟩, hind⟩, hdom⟩ := h
  refine ⟨hlen, hnd, hin, hind, ?_⟩
  intro p hp
  rcases p with ⟨x,y⟩
  change 1 ≤ x ∧ x ≤ n ∧ 1 ≤ y ∧ y ≤ n at hp
  have hxy := hdom (x-1) (by omega) (y-1) (by omega)
  rw [show x-1+1 = x by omega, show y-1+1 = y by omega] at hxy
  exact hxy

-- Domination prevents every single-site extension preserving independence.
theorem maximal {n k : Nat} {s : List Point} (h : certificate n k s)
    (p : Point) (hp : inside n p) (hm : p ∉ s) :
    ¬ independent (p :: s) := by
  intro hi
  rcases h.2.2.2.2 p hp with hs | ⟨a, ha, b, hb, hab, hc⟩
  · exact hm hs
  · have hap : a ≠ p := fun e => hm (e ▸ ha)
    have hbp : b ≠ p := fun e => hm (e ▸ hb)
    have bad := hi a (by simp [ha]) b (by simp [hb]) p (by simp)
    simp [hab, hap, hbp, hc] at bad

end Grid
