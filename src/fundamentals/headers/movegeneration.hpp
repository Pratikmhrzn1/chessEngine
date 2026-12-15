        #pragma once

        #include "types.hpp"

        namespace MoveGen {



        void generatePseudoLegal(const Position &pos, MoveList &moves, bool capturesOnly = false);


        void generateLegal(Position &pos, MoveList &moves);

        } 
