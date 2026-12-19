
const fileInput = document.getElementById("fileInput");
const analyzeBtn = document.getElementById("analyzeBtn");

fileInput.addEventListener("change", () => {
    document.getElementById("fileName").textContent =
        fileInput.files.length
            ? fileInput.files[0].name
            : "Choose a .cpp file";
});

analyzeBtn.addEventListener("click", async () => {

    const file = fileInput.files[0];

    if (!file) {
        alert("Please select a C++ file");
        return;
    }

    const message = document.getElementById("message");
    const report = document.getElementById("report");

    const data = new FormData();
    data.append("file", file);

    analyzeBtn.disabled = true;
    analyzeBtn.textContent = "Analyzing...";
    message.textContent = "Running LLVM analysis...";
    report.textContent = "Please wait...";

    try {
        const response = await fetch("/api/analyze", {
            method: "POST",
            body: data
        });

        const result = await response.json();

        if (!response.ok) {
            throw new Error(result.error || "Analysis failed");
        }

        const output = result.report || "";

        document.getElementById("functions").textContent =
            (output.match(/\[FUNCTION\]/g) || []).length;

        document.getElementById("oop").textContent =
            (output.match(/\[OOP\]/g) || []).length;

        document.getElementById("ev").textContent =
            (output.match(/\[EV\]/g) || []).length;

        report.textContent = output;
        message.textContent = "Analysis completed successfully!";

    } catch (error) {
        message.textContent = "Error: " + error.message;
        report.textContent = error.message;

    } finally {
        analyzeBtn.disabled = false;
        analyzeBtn.textContent = "Analyze EV Code";
    }
});
