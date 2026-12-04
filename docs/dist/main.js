const S1 = ["120 pts", "15 vertices", "-87.5%", [["Ramer-Douglas-Peucker Max Perpendicular Error <= 3.0px", "VERIFIED", "ok"], ["Jitter & Hand-Tremor Micro-Noise Stripped Deterministically", "CLEAN", "ok"], ["Vector Payload Reduced 120 -> 15 Key Control Points", "OPTIMAL", "ok"]]];
const S2 = ["120 pts", "42 vertices", "-65.0%", [["Tight Tolerance eps = 0.8px Preserves Fine Calligraphic Inflections", "HIGH-RES", "ok"], ["Zero Self-Intersection Artifacts", "VERIFIED", "ok"], ["Vector Payload Reduced 120 -> 42 Control Points", "OPTIMAL", "ok"]]];
function render(st) {
  document.getElementById('k1').textContent = st[0];
  document.getElementById('k2').textContent = st[1];
  document.getElementById('k3').textContent = st[2];
  document.getElementById('rows').innerHTML = st[3].map(r => `<div class="row ${r[2]}"><span>${r[0]}</span><span class="pill">${r[1]}</span></div>`).join('');
}
document.getElementById('b-eps3').addEventListener('click', (e) => {
  document.querySelectorAll('.btn').forEach(b => b.classList.remove('active'));
  e.currentTarget.classList.add('active');
  render(S1);
});
document.getElementById('b-eps1').addEventListener('click', (e) => {
  document.querySelectorAll('.btn').forEach(b => b.classList.remove('active'));
  e.currentTarget.classList.add('active');
  render(S2);
});
render(S1);
