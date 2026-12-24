"""Teacher example. Plot supplied observations, including a known gap."""
import argparse
from pathlib import Path

import plotly.graph_objects as go

parser = argparse.ArgumentParser()
parser.add_argument("--out", type=Path, required=True)
args = parser.parse_args()

times_ms = [0, 10, 20, 30, 40]
angles_deg = [0, 2, None, 1, 3]
trace = go.Scatter(x=times_ms, y=angles_deg, mode="lines+markers",
                   connectgaps=False, name="roll")
fig = go.Figure(trace)
fig.update_layout(title="Fixture A | roll", xaxis_title="Time (ms)",
                  yaxis_title="Angle (deg)")
with args.out.open("x", encoding="utf-8") as stream:
    stream.write(fig.to_html(include_plotlyjs=True))
print("Fixture A | samples=5")
