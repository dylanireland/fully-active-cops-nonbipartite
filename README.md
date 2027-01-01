# Non-bipartite graphs whose fully active cop number exceeds the cop number

By Dylan Ireland, January 2027. Not peer reviewed. Corrections are welcome: please open an issue.

Some cops chase a robber through a network. I. Gromovikov, W. B. Kinnersley and B. Seamone asked whether, in a large class of
networks, a rule that forbids everybody to stand still can never make the work of the cops harder [1]. The note in this repository,
[paper.tex](paper.tex), shows that it can.

The paper is on Hexagon: [hexagon:2701.00404](https://hexagonmath.org/2701.00404).

## The game

The network has places, and some pairs of places are joined. First the cops choose their places, then the robber chooses his.
Then they take turns. On their turn every cop may go to a neighboring place, and then the robber may do the same. Everybody
sees everybody. The cops win if one of them is ever on the same place as the robber. The cop number of a network is the number
of cops that are needed.

In the usual game everybody is allowed to stay. In the fully active game nobody is: each cop and the robber must move on every
turn.

A network is called bipartite if its places can be colored black and white so that every move changes the color, like the
moves of a knight on a chessboard. In such networks the duty to move can hurt the cops a lot, because they can have the wrong
color at the wrong time. All networks known to the three authors in which the fully active game needs more cops were of this kind, and the question
was whether this is always so. It is not. This is contained in a paper of D. Ellison from 2019 [3], which the first version of this note did not know. The note gives
other examples, which are small and easy to describe.

## The example

Take a board with 3 rows and 4 columns. Put two chairs on each of the 12 squares. That gives 24 places. From a chair one can
move to any chair on another square in the same row or in the same column, as a rook does. One cannot move to the other
chair on the same square. This network is not bipartite: three squares in one row form a triangle.

- In the usual game two cops are enough, and one is not.
- In the fully active game two cops are not enough, and three are.

Why? In the usual game one cop sits down on the chair beside the robber and waits. From there she reaches every place that he
can reach. So he cannot move any more, and the second cop comes and gets him. If everybody has to move, the cop cannot wait. The
chair beside her is then a safe place for the robber, because she has to leave and cannot step onto it.

The same is true for every board with at least 3 rows and 3 columns and at least two chairs on each square, with one
exception: the board with 3 rows and 3 columns needs three chairs on each square.

## What was known

- The question is Question 2 in the paper of Gromovikov, Kinnersley and Seamone [1]. They also proved that the fully active
  game never needs more than twice as many cops as the usual game, and they used networks with several chairs on each place to
  show that this can happen in the bipartite case.
- T. Chih and L. Scull [2] studied a game in which everybody must move and the robber may step onto a cop without being caught. They
  showed that three cops are needed on every board with at least 3 rows and 3 columns. The note shows that their game is the same as the
  fully active game with enough chairs on each place. So for three or more chairs the result is a short step from theirs. The case of two
  chairs, which gives the example with 24 places, needs its own argument.

- D. Ellison [3] found, for every p from 2 on, networks that need p cops in the usual game and 2p - 1 cops in the fully active game. They contain
  triangles, so they are not bipartite. This already answers the question.

Not known: the smallest example, and whether a network that is not bipartite can need twice as many cops.

## Check it

    python3 verify.py

This needs Python 3.8 or later and no other packages, and it takes about fifteen seconds. The last line has to be CONFIRMED. The
program tests the robber's strategy of the note on all boards with 3 to 6 rows and columns. Then it solves both games completely for
eleven small networks, among them the one with 24 places. It also checks the two graphs with 9 vertices that are mentioned in the last
section of the note.

    sh run_check.sh

This needs a C++ compiler and takes a few seconds. It compiles `check.cpp`, which shares no code with the first program, and solves
the games again for the smallest cases. The line with `m=3 n=4 t=2`, two cops and the fully active game has to say LOSE.

Two more programs made the remarks in the last section of the note. They read lists of graphs from the program `geng`, which is part
of [nauty](https://pallini.di.uniroma1.it/).

    c++ -O2 -std=c++17 -o scan scan.cpp
    geng -cq 9 | ./scan
    c++ -O2 -std=c++17 -o shadow shadow.cpp
    geng -cq 9 | ./shadow

`scan` compares the two games with two cops on every connected graph. With 3 to 10 in the place of 9 it finds no difference, so an example
with cop number 2 has at least 11 places. The run with 10 takes several minutes, the others take seconds. `shadow` finds the graphs that
give an example if every place gets three chairs; with 9 it prints two graphs, with 3 to 8 none.

The programs only cover small cases. That the result holds for all boards rests on the proofs, which do not use them.

How the work was made is stated in the Acknowledgments of the note.

1. I. Gromovikov, W. B. Kinnersley and B. Seamone, [Fully active cops and robbers](https://arxiv.org/abs/1808.06734),
   *Australasian Journal of Combinatorics* 76 (2020), 248-265.
2. T. Chih and L. Scull, [Cops and robbers: a x-homotopy invariant variant](https://arxiv.org/abs/2603.13192), preprint, 2026.
3. D. Ellison, [The impact of loops on the game of cops and robbers on graphs](https://doi.org/10.1016/j.disc.2018.10.010), Discrete Math. 342
   (2019), 917-925. Read in the first chapter of the author's [thesis](https://research-repository.rmit.edu.au/articles/thesis/_/27582003).

The note has the full list of references.

## License and citation

Programs: MIT License. Note and text: CC BY 4.0. See [LICENSE](LICENSE) and [LICENSE-TEXT.md](LICENSE-TEXT.md). To cite
this work, use [CITATION.cff](CITATION.cff) or the "Cite this repository" button on GitHub.
