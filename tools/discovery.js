// SPDX-License-Identifier: MIT
// The generated codebook supplies the same catalog fields and constants as discovery.py.

const words = text => text.toLowerCase().match(/[\p{L}\p{N}]+/gu) || [];
const filler = new Set(SEARCH_FILLER);
const weights = SEARCH_WEIGHTS;
const numbers = SEARCH_NUMBERS;
const conceptPatterns = SEARCH_CONCEPTS;
let previousTerms = null;
let previousConcepts = null;

function queryConcepts(terms) {
  if (terms === previousTerms) return previousConcepts;
  const query = " " + terms.map(stem).join(" ") + " ";
  previousTerms = terms;
  previousConcepts = Object.entries(conceptPatterns).flatMap(([concept, aliases]) => {
    const support = aliases.filter(alias => query.includes(" " + alias + " ")).flatMap(words);
    return support.length ? [[concept, support]] : [];
  });
  return previousConcepts;
}

function stem(term) {
  if (Object.hasOwn(numbers, term)) return numbers[term];
  if (term.length >= 5 && term.endsWith("ies")) return term.slice(0, -3) + "y";
  if (term.length >= 5 && /(?:ches|shes|sses|xes|zzes)$/.test(term)) return term.slice(0, -2);
  if (term.length >= 4 && term.endsWith("s") && !/(?:ss|us|is)$/.test(term)) return term.slice(0, -1);
  return term;
}

function typoDistanceOne(a, b) {
  if (Math.abs(a.length - b.length) > 1) return false;
  if (a.length > b.length) [a, b] = [b, a];
  let offset = 0;
  while (offset < a.length && a[offset] === b[offset]) offset++;
  if (a.length < b.length) return a.slice(offset) === b.slice(offset + 1);
  return offset < a.length && (
    a.slice(offset + 1) === b.slice(offset + 1) ||
    (a[offset] === b[offset + 1] && a[offset + 1] === b[offset] &&
     a.slice(offset + 2) === b.slice(offset + 2))
  );
}

function searchIndex(fields) {
  if (fields === null) return null;
  const vocabulary = fields.slice(0, 4).map(field => new Set(words(field.join(" "))));
  return {
    fields,
    vocabulary,
    inflected: vocabulary.map(field => new Set(Array.from(field, stem))),
    intents: fields[4].map(intent => new Set(words(intent).filter(term => !filler.has(term)).map(stem))),
  };
}

function score(index, terms) {
  const { fields, vocabulary, inflected, intents } = index;
  const phrase = terms.join(" ");
  if (phrase && fields[0].includes(phrase)) return 6000;
  if (phrase && fields[2].includes(phrase)) {
    return 5000 + terms.reduce((total, term) => total +
      Math.max(...vocabulary.map((field, i) => field.has(term) ? weights[i] : 0)), 0);
  }

  const significant = terms.filter(term => !filler.has(term));
  const active = significant.length ? significant : terms;
  let total = 0;
  const missing = [];
  for (const term of active) {
    const canonical = stem(term);
    const hit = Math.max(...vocabulary.map((field, i) => {
      if (field.has(term)) return weights[i];
      if (inflected[i].has(canonical)) return weights[i] - 3;
      if (term.length >= 3 && Array.from(field).some(word => word.startsWith(term))) return weights[i] - 8;
      return 0;
    }));
    if (hit === 0) missing.push(term);
    total += hit;
  }
  if (missing.length === 0) {
    const namePrefix = phrase && fields[0].some(name => name.startsWith(phrase)) ? 50 : 0;
    return 3000 + total + namePrefix;
  }

  const query = new Set(active.map(stem));
  let best = 0;
  for (const intent of intents) {
    const common = Array.from(query).filter(term => intent.has(term)).length;
    if (common >= 2 && 3 * common >= 2 * Math.max(query.size, intent.size)) {
      best = Math.max(best, Math.floor(200 * common / (query.size + intent.size)));
    }
  }
  if (best) return 2000 + best + total;

  const concepts = queryConcepts(terms);
  const common = concepts.filter(([concept]) => fields[5].includes(concept));
  if (common.length >= 2 && 3 * common.length >= 2 * concepts.length &&
      new Set(common.flatMap(([, support]) => support)).size >= 2) {
    return 1500 + Math.min(250, 50 * common.length + total);
  }

  if (missing.length === 1 && missing[0].length >= (active.length === 1 ? 5 : 4)) {
    let bestTypo = 0;
    for (let i = 0; i < 3; i++) {
      for (const candidate of fields[i]) {
        const candidateWords = words(candidate);
        if (candidateWords.some(word => typoDistanceOne(missing[0], word))) {
          const extraWords = Math.max(0, candidateWords.length - active.length);
          bestTypo = Math.max(bestTypo, weights[i] + 8 - Math.min(8, extraWords));
        }
      }
    }
    if (bestTypo) return 1000 + total + bestTypo;
  }
  return null;
}
