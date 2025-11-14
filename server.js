
const express = require('express');
const { execFile } = require('child_process');
const path = require('path');
const app = express();
const PORT = 3000;
app.use(express.static('.'));
app.use(express.json());

app.post('/play', (req, res) => {
  const move = (req.body.move || '').toString().toLowerCase();
  if(!['rock','paper','scissors'].includes(move)) return res.status(400).json({error:'invalid move'});
  const exe = path.join(__dirname, process.platform==='win32' ? 'rps_ai.exe' : 'rps_ai');
  execFile(exe, [move], {timeout:3000}, (err, stdout, stderr) => {
    if(err){
      console.error('exec error:', err, stderr);
      return res.status(500).json({error:'backend error', details: stderr || err.message});
    }
    const out = (stdout || "").trim().split(/\s+/);
    const ai = out[0] || 'rock';
    const predicted = out[1] || '';
    res.json({player: move, ai, predicted});
  });
});

app.listen(PORT, () => console.log(`Server started http://localhost:${PORT}`));
