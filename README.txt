Smart RPS package (frequency + Markov predictor)

How it works:
- C++ AI stores:
  * global counts: rock/paper/scissors
  * last player move
  * transition counts from last->next (Markov)
- Prediction: if transitions from last move exist, predict using them; otherwise use global frequency.
- AI usually plays the counter to the prediction but has a MIX_PCT% chance to play a random move.

Files:
- index.html, style.css, script.js : frontend UI
- server.js : Node express server that spawns rps_ai
- rps_ai.cpp : C++ backend
- counts.txt : initial state file

Quick start:
1) Compile C++:
   g++ rps_ai.cpp -o rps_ai
2) Install express:
   npm install express
3) Run server:
   node server.js
4) Open: http://localhost:3000

Reset counts:
  ./rps_ai reset
