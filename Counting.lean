import Std

/- The finite double count of Section 3 for nonnegative integer weights.
   Multiplying by a common denominator also models rational data.
   No geometric or analytic estimates are assumed to have been proved. -/
namespace Grid.Counting

variable {α β : Type}

def total (f : α → Nat) : List α → Nat
  | [] => 0
  | a :: s => f a + total f s

theorem addTotals (s : List α) (f g : α → Nat) :
    total (fun a => f a + g a) s = total f s + total g s := by
  induction s with
  | nil => rfl
  | cons a s ih => simp only [total, ih]; omega

theorem mono (s : List α) (f g : α → Nat) (h : ∀ a ∈ s, f a ≤ g a) :
    total f s ≤ total g s := by
  induction s with
  | nil => exact Nat.le_refl _
  | cons a s ih =>
    exact Nat.add_le_add (h a (by simp)) (ih (fun b hb => h b (by simp [hb])))

theorem swapTotals (s : List α) (t : List β) (f : α → β → Nat) :
    total (fun a => total (f a) t) s =
    total (fun b => total (fun a => f a b) s) t := by
  induction s with
  | nil =>
    change 0 = total (fun _ => 0) t
    induction t with
    | nil => rfl
    | cons b t ht => simp only [total, ← ht, Nat.zero_add]
  | cons a s ih =>
    simp only [total, ih]
    exact (addTotals t (f a) (fun b => total (fun u => f u b) s)).symm

theorem constantTotal (s : List α) (b : Nat) :
    total (fun _ => b) s = s.length * b := by
  induction s with
  | nil => simp [total]
  | cons a s ih =>
    simp only [total, ih, List.length_cons, Nat.succ_mul]
    exact Nat.add_comm _ _

variable {X P L : Type}

-- Each site is paid for by residual mass or by lines. Each line's charge
-- is paid at least twice by the endpoints. Each endpoint has budget B.
theorem weightedBound (sites : List X) (pts : List P) (lines : List L)
    (w residual : X → Nat) (pay : X → L → Nat) (charge : P → L → Nat)
    (M B : Nat)
    (coverage : ∀ x ∈ sites, w x ≤ residual x + total (pay x) lines)
    (residualCap : total residual sites ≤ M * pts.length)
    (twice : ∀ l ∈ lines,
      total (fun x => pay x l) sites + total (fun x => pay x l) sites ≤
      total (fun p => charge p l) pts)
    (cap : ∀ p ∈ pts, total (charge p) lines ≤ B) :
    2 * total w sites ≤ 2 * (M * pts.length) + pts.length * B := by
  have h := mono sites w (fun x => residual x + total (pay x) lines) coverage
  rw [addTotals sites residual (fun x => total (pay x) lines),
      swapTotals sites lines pay] at h
  let bill := fun l => total (fun x => pay x l) sites
  have d := mono lines (fun l => bill l + bill l)
    (fun l => total (fun p => charge p l) pts) twice
  rw [addTotals lines bill bill, ← swapTotals pts lines charge] at d
  have e := mono pts (fun p => total (charge p) lines) (fun _ => B) cap
  rw [constantTotal] at e
  unfold bill at d
  omega

#print axioms weightedBound
end Grid.Counting
