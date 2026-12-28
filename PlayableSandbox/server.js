const http = require('http');
const fs = require('fs');
const path = require('path');

const PORT = 8090;
const PUBLIC_DIR = path.resolve(__dirname);

const MIME_TYPES = {
    '.html': 'text/html',
    '.css': 'text/css',
    '.js': 'text/javascript',
    '.json': 'application/json',
    '.png': 'image/png',
    '.jpg': 'image/jpeg',
    '.svg': 'image/svg+xml'
};

const server = http.createServer((req, res) => {
    let reqPath = req.url.split('?')[0];
    if (reqPath === '/' || reqPath === '') reqPath = '/index.html';

    const safePath = path.normalize(reqPath).replace(/^(\.\.[\/\\])+/, '');
    const filePath = path.join(PUBLIC_DIR, safePath);
    const ext = path.extname(filePath).toLowerCase();
    const contentType = MIME_TYPES[ext] || 'application/octet-stream';

    console.log(`[REQ] ${req.method} ${req.url} -> ${filePath}`);

    fs.readFile(filePath, (err, content) => {
        if (err) {
            console.error(`[ERR] File not found: ${filePath}`);
            res.writeHead(404, { 'Content-Type': 'text/plain' });
            res.end(`File Not Found: ${filePath}`);
        } else {
            res.writeHead(200, {
                'Content-Type': contentType,
                'Content-Length': Buffer.byteLength(content),
                'Cache-Control': 'no-store, no-cache, must-revalidate',
                'Access-Control-Allow-Origin': '*'
            });
            res.end(content);
        }
    });
});

server.listen(PORT, '0.0.0.0', () => {
    console.log(`=================================================================`);
    console.log(` PROJECT MAYAPURI GAME SERVER ACTIVE ON PORT ${PORT} `);
    console.log(` SERVING DIRECTORY: ${PUBLIC_DIR}`);
    console.log(` ACCESS URL: http://localhost:${PORT}/`);
    console.log(`=================================================================`);
});
