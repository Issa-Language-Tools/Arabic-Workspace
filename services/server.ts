import express from "express";
import cors from "cors";

import { searchLughatana } from "./dictionaries/lughatunaSearch.ts";
import { searchWiktionary } from "./dictionaries/wiktionarySearch.ts";

const app = express();
const PORT = Number(process.env.PORT ?? 8420);
const HOST = "127.0.0.1";

app.use(cors());
app.use(express.json());
app.set("json spaces", 2);

app.get("/health", (_req, res) => {
  res.status(200).json({ ok: true });
});

app.post("/lookup", async (req, res) => {
  try {
    const { word } = req.body;

    if (!word || typeof word !== "string") {
      throw new Error("invalid word");
    }

    const results = [await searchLughatana(word), await searchWiktionary(word)];

    res.status(200).json(results);
  } catch (error: any) {
    console.log("Server error in /lookup:", error.message);
    res.status(400).json({ error: error.message });
  }
});

const server = app.listen(PORT, HOST, () => {
  console.log(`dictionary service listening on http://${HOST}:${PORT}`);
});

server.on("error", (error: any) => {
  if (error.code !== "EADDRINUSE") {
    console.error(`dictionary service failed to start: ${error.message}`);
    process.exit(1);
  }

  // The port is already taken. If an instance of this service is already
  // running, reuse it; otherwise fail with a clear message instead of an
  // unhandled 'error' crash.
  fetch(`http://${HOST}:${PORT}/health`)
    .then((res) => {
      if (res.ok) {
        console.log(
          `dictionary service already running on http://${HOST}:${PORT} — reusing it`,
        );
        process.exit(0);
      }
      console.error(`port ${PORT} is already in use by another process`);
      process.exit(1);
    })
    .catch(() => {
      console.error(`port ${PORT} is already in use by another process`);
      process.exit(1);
    });
});
