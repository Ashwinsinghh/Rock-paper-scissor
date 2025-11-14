const btnRock = document.getElementById('btn-rock');
const btnPaper = document.getElementById('btn-paper');
const btnScissors = document.getElementById('btn-scissors');
const playerChoice = document.getElementById('playerChoice');
const aiChoice = document.getElementById('aiChoice');
const resultEl = document.getElementById('result');
const youScoreEl = document.getElementById('youScore');
const aiScoreEl = document.getElementById('aiScore');
const historyEl = document.getElementById('history');

let youScore = 0, aiScore = 0;

async function play(move) {
  playerChoice.textContent = move;
  resultEl.textContent = 'Thinking...';

  try {
    const res = await fetch('/play', {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ move })
    });

    if (!res.ok) throw new Error('Server error');

    const data = await res.json();
    aiChoice.textContent = data.ai;

    let resultText = '';
    if (data.ai === move) {
      resultText = 'Draw';
    } else if (
      (move === 'rock' && data.ai === 'scissors') ||
      (move === 'paper' && data.ai === 'rock') ||
      (move === 'scissors' && data.ai === 'paper')
    ) {
      resultText = 'You win';
      youScore++;
    } else {
      resultText = 'AI wins';
      aiScore++;
    }

    // ✅ Only show result — no AI prediction
    resultEl.textContent = resultText;

    youScoreEl.textContent = youScore;
    aiScoreEl.textContent = aiScore;

    historyEl.innerHTML =
      `<div>${new Date().toLocaleTimeString()} — You: ${move} • AI: ${data.ai} • ${resultText}</div>` +
      historyEl.innerHTML;

  } catch (e) {
    resultEl.textContent = 'Error: ' + e.message;
  }
}

btnRock.addEventListener('click', () => play('rock'));
btnPaper.addEventListener('click', () => play('paper'));
btnScissors.addEventListener('click', () => play('scissors'));
