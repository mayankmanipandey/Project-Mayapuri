const fs = require('fs');
const path = require('path');

const srcPath = path.join(__dirname, 'three.core.js');
const outPath = path.join(__dirname, 'three.standalone.js');

let code = fs.readFileSync(srcPath, 'utf8');

// Replace the final export { ... } with window.THREE = { ... }
const exportIndex = code.lastIndexOf('export {');
if (exportIndex === -1) {
    console.error('Could not find export statement in three.core.js');
    process.exit(1);
}

const beforeExport = code.substring(0, exportIndex);
const exportPart = code.substring(exportIndex);
const transformedExport = exportPart.replace(/^export\s*\{/, 'window.THREE = {');

const bundledCode = `
(function(window) {
${beforeExport}
${transformedExport}
})(typeof window !== 'undefined' ? window : globalThis);
`;

fs.writeFileSync(outPath, bundledCode, 'utf8');
console.log('Successfully generated three.standalone.js! Size:', bundledCode.length);
