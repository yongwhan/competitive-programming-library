// SPDX-License-Identifier: MIT
// The generated codebook supplies the same catalog fields and constants as discovery.py.

const words = text => text.toLowerCase().match(/[\p{L}\p{N}]+/gu) || [];
// Mirrors problem_url_key() in discovery.py.
function queryTerms(text) {
  const match = text.trim().match(/^https?:\/\/([^/?#]+)(\/[^?#]*)?(?:\?([^#]*))?(?:#.*)?$/i);
  if (!match) return words(text);
  const host = match[1].toLowerCase();
  const path = (match[2] || "").replace(/\/+$/, "");
  if (host === "judge.u-aizu.ac.jp" && path === "/onlinejudge/description.jsp") {
    const id = (match[3] || "").match(/(?:^|&)id=([A-Za-z0-9_]+)(?:&|$)/);
    if (id) return ["url:onlinejudge.u-aizu.ac.jp/problems/" + id[1].toUpperCase()];
  }
  if (host === "onlinejudge.u-aizu.ac.jp") {
    const id = path.match(/^\/problems\/([A-Za-z0-9_]+)$/);
    if (id) return ["url:" + host + "/problems/" + id[1].toUpperCase()];
  }
  if (host === "codeforces.com" || host === "www.codeforces.com") {
    const id = path.match(/^\/(?:problemset\/problem\/([0-9]+)|contest\/([0-9]+)\/problem)\/([A-Za-z][0-9]*)$/);
    if (id) return ["url:codeforces.com/problemset/problem/" + (id[1] || id[2]) + "/" + id[3].toUpperCase()];
  }
  return ["url:" + host + path];
}
const filler = new Set(SEARCH_FILLER);
const weights = SEARCH_WEIGHTS;
const numbers = SEARCH_NUMBERS;
const conceptPatterns = SEARCH_CONCEPTS;
const conceptGaps = new Set(SEARCH_CONCEPT_GAPS);
const exactJudgeId = new RegExp(SEARCH_JUDGE_ID);
const descriptionFiller = new Set(DESCRIPTION_FILLER);
const descriptionAliases = DESCRIPTION_ALIASES;
const descriptionWeights = DESCRIPTION_WEIGHTS;

function descriptionTokens(text) {
  return words(text).filter(term => term.length >= 3 && /^\p{L}+$/u.test(term) &&
    !descriptionFiller.has(term)).map(term => {
      const inflected = stem(term);
      if (Object.hasOwn(descriptionAliases, term)) return descriptionAliases[term];
      return Object.hasOwn(descriptionAliases, inflected) ? descriptionAliases[inflected] : inflected;
    });
}

function adjacentPairs(tokens) {
  return tokens.slice(1).map((term, i) => tokens[i] + " " + term);
}

function descriptionIndex(fields) {
  const vocabulary = new Map();
  const pairs = new Set();
  for (const [weight, phrases] of [
    [5, [...fields[0], ...fields[1], ...fields[4]]],
    [4, fields[2]],
    [3, fields[7].slice(0, 1)],
    [2, [fields[3][1], ...fields[7].slice(1)]],
  ]) {
    for (const phrase of phrases) {
      const tokens = descriptionTokens(phrase);
      for (const term of tokens) if (!vocabulary.has(term)) vocabulary.set(term, weight);
      for (const pair of adjacentPairs(tokens)) pairs.add(pair);
    }
  }
  return {vocabulary, pairs};
}

function descriptionScore(index, prepared, terms) {
  if (!prepared.description) {
    const tokens = descriptionTokens(terms.join(" "));
    const query = new Map(tokens.map(term => [term,
      Object.hasOwn(descriptionWeights, term) ? descriptionWeights[term] : 10]));
    prepared.description = {query, pairs: new Set(adjacentPairs(tokens))};
  }
  const {query, pairs} = prepared.description;
  if (query.size < 3) return null;
  index.description ??= descriptionIndex(index.fields);
  const matches = [...query].filter(([term]) => index.description.vocabulary.has(term));
  const support = matches.reduce((sum, [, rarity]) => sum + rarity, 0);
  const mass = [...query.values()].reduce((sum, rarity) => sum + rarity, 0);
  const commonPairs = [...pairs].filter(pair => index.description.pairs.has(pair));
  if (matches.length < 3 || 4 * support < mass ||
      (matches.filter(([term]) => index.description.vocabulary.get(term) >= 3).length < 2 &&
       !commonPairs.length)) return null;

  const strength = matches.reduce((sum, [term, rarity]) =>
    sum + rarity * index.description.vocabulary.get(term), 0);
  const adjacency = commonPairs.reduce((sum, pair) => {
    const [a, b] = pair.split(" ");
    return sum + Math.min(query.get(a), query.get(b));
  }, 0);
  const evidence = Math.floor((strength + 3 * adjacency) * 10 / Math.max(10, Math.min(20, query.size)));
  return evidence >= 60 ? 100 + Math.min(899, evidence) : null;
}

let previousTerms = null;
let previousConcepts = null;

function queryConcepts(terms) {
  if (terms === previousTerms) return previousConcepts;
  const query = " " + terms.filter(term => !conceptGaps.has(term)).map(stem).join(" ") + " ";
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
    ordered: vocabulary.map(field => Array.from(field).sort()),
    intents: fields[4].map(intent => new Set(words(intent).filter(term => !filler.has(term)).map(stem))),
  };
}

function hasPrefix(ordered, term) {
  let low = 0;
  let high = ordered.length;
  while (low < high) {
    const mid = (low + high) >>> 1;
    if (ordered[mid] < term) low = mid + 1;
    else high = mid;
  }
  return low < ordered.length && ordered[low].startsWith(term);
}

const preparedQueries = new WeakMap();

function prepareQuery(terms) {
  let prepared = preparedQueries.get(terms);
  if (!prepared) {
    const significant = terms.filter(term => !filler.has(term));
    const active = significant.length ? significant : terms;
    const normalized = active.map(stem);
    const phrase = terms.join(" ");
    prepared = { phrase, active, normalized, query: new Set(normalized), judgeId: exactJudgeId.test(phrase) };
    preparedQueries.set(terms, prepared);
  }
  return prepared;
}

function score(index, terms) {
  const { fields, vocabulary, inflected, ordered, intents } = index;
  if (terms.length === 1 && terms[0].startsWith("url:")) {
    return fields[6].includes(terms[0].slice(4)) ? 7000 : null;
  }
  const prepared = prepareQuery(terms);
  const { phrase, active, normalized, query, judgeId } = prepared;
  if (phrase && fields[0].includes(phrase)) return 6000;
  const exactProblem = phrase && fields[2].includes(phrase);
  if (judgeId && !exactProblem) return null;
  if (exactProblem) {
    return 5000 + terms.reduce((total, term) => total +
      Math.max(...vocabulary.map((field, i) => field.has(term) ? weights[i] : 0)), 0);
  }

  let total = 0;
  const missing = [];
  for (let position = 0; position < active.length; position++) {
    const term = active[position];
    const canonical = normalized[position];
    let hit = 0;
    for (let i = 0; i < weights.length && weights[i] > hit; i++) {
      if (vocabulary[i].has(term)) {
        hit = weights[i];
        break;
      }
      if (inflected[i].has(canonical)) hit = Math.max(hit, weights[i] - 3);
      else if (term.length >= 3 && hasPrefix(ordered[i], term)) hit = Math.max(hit, weights[i] - 8);
    }
    if (hit === 0) missing.push(term);
    total += hit;
  }
  const namePrefix = phrase && fields[0].some(name => name.startsWith(phrase));
  const last = active[active.length - 1];
  const partialName = active.length >= 2 && last.length === 2 &&
    missing.length === 1 && missing[0] === last && namePrefix;
  if (missing.length === 0 || partialName) return 3000 + total + (namePrefix ? 50 : 0);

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
  return descriptionScore(index, prepared, terms);
}
