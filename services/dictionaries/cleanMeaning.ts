// Shared meaning sanitizer: strip Unicode bidi/directional control marks and
// collapse whitespace so glosses render cleanly without dropping Arabic
// script or parenthetical glosses (e.g. lughatuna's "(ه = s.th.)").

// Unicode bidi / directional marks.
const bidiMarks = /[\u200E\u200F\u202A-\u202E\u2066-\u2069]/g;

export function sanitizeMeaning(text: string): string {
  return text
    .replace(bidiMarks, "")
    .replace(/\s+/g, " ")
    .trim();
}
