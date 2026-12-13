if (location.protocol === 'file:') {
  for (const link of document.querySelectorAll('[data-local-home]')) {
    link.setAttribute('href', link.dataset.localHome);
  }
} else if (location.pathname.endsWith('/index.html')) {
  const home = new URL('./', location.href);
  home.search = location.search;
  home.hash = location.hash;
  history.replaceState(history.state, '', home);
}
