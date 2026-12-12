# move_make / move_unmake

What each move type changes. `—` means "same as the cell to the left".

Promotion is not a column: it only changes the `squares[to]` row (the promoted piece
is placed instead of the pawn), so it combines freely with MOVE and CAPTURE.

| Board / Undo | MOVE | DOUBLE PUSH | CAPTURE | EN PASSANT | CASTLE |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Board** | | | | | |
| `squares[from]` | `EMPTY` | — | — | — | — |
| `squares[to]` | `promotion * side` or `piece of squares[from]` | — | — | `+ captured pawn square (behind to) = EMPTY` | `+ rook moves (h->f or a->d)` |
| `side_to_move` | `*= -1` | — | — | — | — |
| `halfmove_clock` | `pawn -> 0`, `other -> +1` | `0` | `0` | `0` | `+1` |
| `fullmove_number` | `+1 if black played` | — | — | — | — |
| `castling_rights` | `clear bits if from or to is a1, e1, h1, a8, e8, h8` | — | — | — | — |
| `en_passant_sq` | `NO_SQUARE` | `square the pawn skipped (between from and to)` | `NO_SQUARE` | — | — |
| **Undo** | | | | | |
| `halfmove_clock` | `old board.halfmove_clock` | — | — | — | — |
| `fullmove_number` | `old board.fullmove_number` | — | — | — | — |
| `castling_rights` | `old board.castling_rights` | — | — | — | — |
| `en_passant_sq` | `old board.en_passant_sq` | — | — | — | — |
| `capture_sq` (`int8_t`) | `NO_SQUARE` | — | `move.to_square` | `captured pawn square (behind to)` | `NO_SQUARE` |
| `capture_piece` (`int8_t`) | `EMPTY` | — | `board.squares[capture_sq]` | — | `EMPTY` |

Rule: every Board row that changes needs an Undo row, except `side_to_move`
(flipping it back is enough). `from` / `to` come from the `move` argument.
