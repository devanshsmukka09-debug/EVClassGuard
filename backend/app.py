
from flask import Flask, request, jsonify, render_template
from pathlib import Path
import subprocess
import tempfile

app = Flask(__name__)

ROOT = Path(__file__).resolve().parent.parent
PLUGIN = ROOT / "build" / "EVClassGuard.so"

app.config["MAX_CONTENT_LENGTH"] = 1024 * 1024


@app.route("/")
def home():
    return render_template("index.html")


@app.route("/api/analyze", methods=["POST"])
def analyze():

    if "file" not in request.files:
        return jsonify({"error": "No file uploaded"}), 400

    file = request.files["file"]

    if not file.filename.lower().endswith(".cpp"):
        return jsonify({"error": "Upload a CPP file"}), 400

    if not PLUGIN.exists():
        return jsonify({"error": "LLVM plugin not found"}), 500

    try:
        with tempfile.TemporaryDirectory() as temp:

            source = Path(temp) / "input.cpp"
            ir_file = Path(temp) / "input.ll"

            file.save(source)

            compile_result = subprocess.run(
                [
                    "clang++", "-S", "-emit-llvm",
                    "-O0", "-fno-discard-value-names",
                    str(source), "-o", str(ir_file)
                ],
                capture_output=True,
                text=True,
                timeout=20
            )

            if compile_result.returncode != 0:
                return jsonify({
                    "error": compile_result.stderr
                }), 400

            result = subprocess.run(
                [
                    "opt",
                    "-load-pass-plugin", str(PLUGIN),
                    "-passes=ev-class-guard",
                    "-disable-output", str(ir_file)
                ],
                capture_output=True,
                text=True,
                timeout=20
            )

            if result.returncode != 0:
                return jsonify({
                    "error": result.stderr
                }), 500

            return jsonify({
                "status": "success",
                "message": "EV analysis completed",
                "report": result.stderr
            })

    except subprocess.TimeoutExpired:
        return jsonify({"error": "Analysis timed out"}), 408

    except Exception as e:
        return jsonify({"error": str(e)}), 500


if __name__ == "__main__":
    app.run(host="127.0.0.1", port=5000, debug=False)
