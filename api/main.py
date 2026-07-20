from fastapi import FastAPI
from api.routers import variant_caller
from fastapi.middleware.cors import CORSMiddleware
import uvicorn

app = FastAPI(
    title="Omni-Genome-Synthesizer API",
    description="High-performance Bioinformatics & Genomics platform",
    version="1.0.0"
)

# Allow React frontend to connect
app.add_middleware(
    CORSMiddleware,
    allow_origins=["*"],
    allow_methods=["*"],
    allow_headers=["*"],
)

app.include_router(variant_caller.router)

@app.get("/health")
def health_check():
    return {"status": "online", "engine": "Omni-Genome Variant Caller Active"}

if __name__ == "__main__":
    print("🚀 Starting Omni-Genome-Synthesizer API Server on port 8000...")
    uvicorn.run("main:app", host="0.0.0.0", port=8000, reload=True)
