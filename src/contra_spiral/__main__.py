"""CLI: python -m contra_spiral "proposal" [--evidence "..."] [--approve]"""
import argparse, json, sys
from .engine import SpiralEngine


def main(argv=None):
    p = argparse.ArgumentParser(prog="contra-spiral",
        description="Contra-Generative Spiral Union v1.0 — one human-supervised spiral turn (SIMULATED agents, no external actions).")
    p.add_argument("proposal", help="The proposal/claim to generate, contradict, investigate, validate and reconstruct.")
    p.add_argument("--evidence", action="append", default=[], help="Evidence item (repeatable).")
    p.add_argument("--approve", action="store_true",
                   help="Human approval to PRESERVE the result in the evidence ledger.")
    args = p.parse_args(argv)
    engine = SpiralEngine()
    result = engine.run_cycle(args.proposal, evidence=args.evidence,
                              human_approved=args.approve)
    print(json.dumps(result.to_dict(), indent=2, ensure_ascii=False))
    if result.preserved:
        print("\n--- DISTRIBUTE (ledger export; nothing was sent) ---")
        print(engine.distribute())
    else:
        print("\nNot preserved: re-run with --approve for human-authorized preservation.",
              file=sys.stderr)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
